// Headless export: decompiled C for every function, plus a function index with sizes and callees.
//@category aucdtect
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import java.io.*;
import java.util.*;

public class ExportDecomp extends GhidraScript {
    @Override
    public void run() throws Exception {
        String outDir = getScriptArgs().length > 0 ? getScriptArgs()[0] : ".";
        DecompInterface di = new DecompInterface();
        di.openProgram(currentProgram);
        try (PrintWriter c = new PrintWriter(new File(outDir, "decomp.c"));
             PrintWriter idx = new PrintWriter(new File(outDir, "functions.tsv"))) {
            idx.println("addr\tname\tbytes\tthunk\tcallees");
            for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
                StringBuilder callees = new StringBuilder();
                for (Function g : f.getCalledFunctions(monitor)) callees.append(g.getName()).append(',');
                idx.printf("%s\t%s\t%d\t%b\t%s%n", f.getEntryPoint(), f.getName(),
                        f.getBody().getNumAddresses(), f.isThunk(), callees);
                if (f.isThunk() || f.isExternal()) continue;
                DecompileResults r = di.decompileFunction(f, 120, monitor);
                c.printf("/* ==== %s @ %s ==== */%n", f.getName(), f.getEntryPoint());
                c.println(r.decompileCompleted() ? r.getDecompiledFunction().getC() : "/* decompile failed: " + r.getErrorMessage() + " */");
            }
        }
        di.dispose();
    }
}
