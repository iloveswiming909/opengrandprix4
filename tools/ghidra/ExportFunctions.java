// Ghidra headless post-script: Ghidra's OWN function list, as JSON lines.
//
//   analyzeHeadless <proj_dir> GP4 -process GP4.exe -noanalysis -readOnly -scriptPath tools/ghidra
//       -postScript ExportFunctions.java <out.jsonl>
//
// One line per function Ghidra's auto-analysis created (run it before ExportDecomp.java, which
// creates functions at gp4re's starts): entry, body ranges, name, name source, thunk flag, calling
// convention, and the Function ID analyzer's bookmark text when FID matched a library signature.
// tools/reconcile_starts.py uses it as the second, independent start list (phase 1, C4).
// @category gp4re
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.AddressRange;
import ghidra.program.model.listing.Bookmark;
import ghidra.program.model.listing.BookmarkManager;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;

import java.io.BufferedWriter;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Paths;
import java.util.Iterator;

public class ExportFunctions extends GhidraScript {

    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 1) {
            printerr("usage: ExportFunctions.java <out.jsonl>");
            return;
        }
        BookmarkManager bm = currentProgram.getBookmarkManager();
        int n = 0;
        try (BufferedWriter out = Files.newBufferedWriter(Paths.get(args[0]), StandardCharsets.UTF_8)) {
            FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
            while (it.hasNext() && !monitor.isCancelled()) {
                Function f = it.next();
                if (f.isExternal()) {
                    continue;
                }
                StringBuilder ranges = new StringBuilder("[");
                for (AddressRange r : f.getBody()) {
                    if (ranges.length() > 1) {
                        ranges.append(',');
                    }
                    ranges.append('[').append(r.getMinAddress().getOffset()).append(',')
                          .append(r.getMaxAddress().getOffset() + 1).append(']');
                }
                ranges.append(']');
                String fid = null;
                Iterator<Bookmark> bit = bm.getBookmarksIterator(f.getEntryPoint(), true);
                while (bit.hasNext()) {
                    Bookmark b = bit.next();
                    if (!b.getAddress().equals(f.getEntryPoint())) {
                        break;
                    }
                    if (b.getCategory() != null && b.getCategory().contains("Function ID")) {
                        fid = b.getComment();
                    }
                }
                Function thunked = f.isThunk() ? f.getThunkedFunction(false) : null;
                out.write("{\"addr\":" + f.getEntryPoint().getOffset() + ",\"body\":" + ranges +
                    ",\"name\":" + q(f.getName(true)) + ",\"source\":" + q(f.getSymbol().getSource().toString()) +
                    ",\"thunk\":" + f.isThunk() +
                    (thunked != null ? ",\"thunk_of\":" + thunked.getEntryPoint().getOffset() : "") +
                    ",\"cc\":" + q(f.getCallingConventionName()) +
                    ",\"fid\":" + q(fid) + "}\n");
                n++;
            }
        }
        println("gp4re functions: wrote " + n + " functions");
    }

    private static String q(String s) {
        if (s == null) {
            return "null";
        }
        StringBuilder b = new StringBuilder(s.length() + 16).append('"');
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            switch (c) {
                case '"': b.append("\\\""); break;
                case '\\': b.append("\\\\"); break;
                case '\n': b.append("\\n"); break;
                case '\r': b.append("\\r"); break;
                case '\t': b.append("\\t"); break;
                default:
                    if (c < 0x20) {
                        b.append(String.format("\\u%04x", (int) c));
                    }
                    else {
                        b.append(c);
                    }
            }
        }
        return b.append('"').toString();
    }
}
