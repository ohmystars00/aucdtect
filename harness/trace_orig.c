/*
 * Probe the original binary's internal state with ptrace breakpoints (no gdb needed).
 *
 * Usage: trace_orig [--rt sarge|modern] PROBE... -- [auCDtect args...]
 *   PROBE = ADDR:eax            print eax (as int) each time ADDR is reached
 *         | ADDR:ebp±OFF:dN     print N doubles at ebp±OFF
 *         | ADDR:ebp±OFF:iN     print N ints at ebp±OFF
 *         | ADDR:abs:HEX:dN     print N doubles at an absolute address
 *   ADDR is the address of an instruction start; the probe fires before it executes.
 * Probe output goes to stderr as "probe <addr> <spec> v1 v2 ...", program output is untouched.
 * Build natively (x86_64): gcc -O2 -o harness/trace_orig harness/trace_orig.c
 * Must run outside the Claude Code sandbox (ptrace, and the 32-bit tracee).
 */
#include <errno.h>
#include <limits.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ptrace.h>
#include <sys/user.h>
#include <sys/wait.h>
#include <unistd.h>

typedef struct {
    unsigned long addr;
    char spec[64];
    int kind;          /* 0 eax, 1 doubles, 2 ints */
    int rel_ebp;       /* address is ebp + off, else absolute */
    long off;
    int n;
    long orig;         /* original word at addr */
} probe;

static probe P[64];
static int np;

static void die(const char *m) { perror(m); exit(2); }

static void parse(const char *s, probe *p)
{
    char buf[128], *a, *b, *c;
    snprintf(buf, sizeof buf, "%s", s);
    snprintf(p->spec, sizeof p->spec, "%s", s);
    a = strtok(buf, ":");
    b = strtok(NULL, ":");
    c = strtok(NULL, ":");
    if (!a || !b) { fprintf(stderr, "bad probe %s\n", s); exit(2); }
    p->addr = strtoul(a, NULL, 16);
    if (strcmp(b, "eax") == 0) { p->kind = 0; return; }
    if (strncmp(b, "ebp", 3) == 0) {
        p->rel_ebp = 1;
        p->off = strtol(b + 3, NULL, 16);
    } else if (strcmp(b, "abs") == 0 && c) {
        p->off = (long)strtoul(c, NULL, 16);
        c = strtok(NULL, ":");
    } else { fprintf(stderr, "bad probe %s\n", s); exit(2); }
    if (!c || (c[0] != 'd' && c[0] != 'i')) { fprintf(stderr, "bad probe %s\n", s); exit(2); }
    p->kind = c[0] == 'd' ? 1 : 2;
    p->n = atoi(c + 1);
}

static long peek(pid_t pid, unsigned long a, int *ok)
{
    long v;
    errno = 0;
    v = ptrace(PTRACE_PEEKTEXT, pid, (void *)a, NULL);
    *ok = errno == 0;
    return v;
}

static void report(pid_t pid, probe *p, struct user_regs_struct *r)
{
    int i, ok;
    unsigned long base = p->rel_ebp ? (unsigned long)((unsigned int)r->rbp + p->off) & 0xffffffffUL
                                    : (unsigned long)p->off;
    fprintf(stderr, "probe %08lx %s", p->addr, p->spec);
    if (p->kind == 0)
        fprintf(stderr, " %d", (int)(unsigned int)r->rax);
    for (i = 0; i < p->n; i++) {
        if (p->kind == 1) {
            unsigned long lo = (unsigned long)peek(pid, base + i * 8, &ok) & 0xffffffffUL;
            unsigned long hi = (unsigned long)peek(pid, base + i * 8 + 4, &ok) & 0xffffffffUL;
            unsigned long bits = lo | hi << 32;
            double d;
            memcpy(&d, &bits, 8);
            fprintf(stderr, " %.17g", d);
        } else {
            fprintf(stderr, " %d", (int)peek(pid, base + i * 4, &ok));
        }
    }
    fprintf(stderr, "\n");
}

int main(int argc, char **argv)
{
    const char *rt = "sarge";
    char root[PATH_MAX], loader[PATH_MAX + 64], libpath[2 * PATH_MAX + 64], prog[PATH_MAX + 64];
    char **cargv;
    int i, st, armed = 0, k;
    pid_t pid;

    for (i = 1; i < argc && strcmp(argv[i], "--") != 0; i++) {
        if (strcmp(argv[i], "--rt") == 0 && i + 1 < argc) { rt = argv[++i]; continue; }
        if (np == 64) { fprintf(stderr, "too many probes\n"); return 2; }
        parse(argv[i], &P[np++]);
    }
    if (i == argc) { fprintf(stderr, "usage: trace_orig PROBE... -- args\n"); return 2; }
    i++;

    /* Project root = parent of this executable's directory. */
    {
        ssize_t n = readlink("/proc/self/exe", root, sizeof root - 1);
        if (n < 0) die("readlink");
        root[n] = 0;
        *strrchr(root, '/') = 0;
        *strrchr(root, '/') = 0;
    }
    if (strcmp(rt, "sarge") == 0) {
        snprintf(loader, sizeof loader, "%s/tools/i386-sarge/lib/ld-linux.so.2", root);
        snprintf(libpath, sizeof libpath, "%s/tools/i386-sarge/lib:%s/tools/i386-sarge/usr/lib", root, root);
    } else {
        snprintf(loader, sizeof loader, "%s/tools/i386-modern/lib/i386-linux-gnu/ld-linux.so.2", root);
        snprintf(libpath, sizeof libpath, "%s/tools/i386-modern/lib/i386-linux-gnu:%s/tools/i386-modern/usr/lib",
                 root, root);
    }
    snprintf(prog, sizeof prog, "%s/original/auCDtect", root);
    cargv = calloc(argc + 4, sizeof *cargv);
    cargv[0] = loader;
    cargv[1] = "--library-path";
    cargv[2] = libpath;
    cargv[3] = prog;
    for (k = 4; i < argc; i++, k++)
        cargv[k] = argv[i];

    pid = fork();
    if (pid < 0) die("fork");
    if (pid == 0) {
        ptrace(PTRACE_TRACEME, 0, NULL, NULL);
        execv(loader, cargv);
        _exit(127);
    }
    if (waitpid(pid, &st, 0) < 0) die("waitpid");
    /* The loader maps the program later: stop at each syscall until its text is readable. */
    while (!armed) {
        int ok;
        long w = peek(pid, P[0].addr, &ok);
        (void)w;
        if (ok) {
            for (k = 0; k < np; k++) {
                P[k].orig = peek(pid, P[k].addr, &ok);
                if (!ok) die("peek");
                if (ptrace(PTRACE_POKETEXT, pid, (void *)P[k].addr,
                           (void *)((P[k].orig & ~0xffL) | 0xcc)) < 0)
                    die("poke");
            }
            armed = 1;
            break;
        }
        if (ptrace(PTRACE_SYSCALL, pid, NULL, NULL) < 0) die("syscall");
        if (waitpid(pid, &st, 0) < 0) die("waitpid");
        if (WIFEXITED(st) || WIFSIGNALED(st)) { fprintf(stderr, "tracee ended before arming\n"); return 2; }
    }
    {
        int sig = 0;
        for (;;) {
            if (ptrace(PTRACE_CONT, pid, NULL, (void *)(long)sig) < 0) die("cont");
            sig = 0;
            if (waitpid(pid, &st, 0) < 0) die("waitpid");
            if (WIFEXITED(st)) return WEXITSTATUS(st);
            if (WIFSIGNALED(st)) return 128 + WTERMSIG(st);
            if (WSTOPSIG(st) != SIGTRAP) {
                sig = WSTOPSIG(st); /* pass the signal on */
                continue;
            }
            {
                struct user_regs_struct r;
                unsigned long at;
                if (ptrace(PTRACE_GETREGS, pid, NULL, &r) < 0) die("getregs");
                at = (unsigned long)(unsigned int)r.rip - 1;
                for (k = 0; k < np && P[k].addr != at; k++)
                    ;
                if (k == np) { fprintf(stderr, "unexpected trap at %08lx\n", at); return 2; }
                report(pid, &P[k], &r);
                /* Step over the original instruction, then re-arm. */
                ptrace(PTRACE_POKETEXT, pid, (void *)P[k].addr, (void *)P[k].orig);
                r.rip = at;
                ptrace(PTRACE_SETREGS, pid, NULL, &r);
                if (ptrace(PTRACE_SINGLESTEP, pid, NULL, NULL) < 0) die("step");
                if (waitpid(pid, &st, 0) < 0) die("waitpid");
                if (WIFEXITED(st)) return WEXITSTATUS(st);
                ptrace(PTRACE_POKETEXT, pid, (void *)P[k].addr, (void *)((P[k].orig & ~0xffL) | 0xcc));
            }
        }
    }
}
