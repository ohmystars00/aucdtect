# C reference build. Both variants are 32-bit x87 at -O0, like the original.
#   aucd-sarge : linked against Debian sarge glibc 2.3.2 (same libm as the original ran with)
#   aucd-modern: linked against modern i386 glibc (for measuring libm sensitivity)
# Binaries must run outside the Claude Code sandbox (its seccomp filter blocks 32-bit syscalls).
CFLAGS = -O0 -mfpmath=387 -Wall -Wno-unused-but-set-variable
all: aucd-sarge aucd-modern aucd-modern-nodf
aucd-sarge: aucd.c weights.h
	../harness/cc32-sarge.sh $(CFLAGS) aucd.c -o $@
aucd-modern: aucd.c weights.h
	../harness/cc32.sh $(CFLAGS) aucd.c -o $@ -lm
# Modern libm without the double-free abort: measures how much libm rounding moves the output.
aucd-modern-nodf: aucd.c weights.h
	../harness/cc32.sh $(CFLAGS) -DAUCD_NO_DOUBLE_FREE aucd.c -o $@ -lm
clean:
	rm -f aucd-sarge aucd-modern aucd-modern-nodf
