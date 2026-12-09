# Track documentation checked for TrackSector (2026-12-08)

The in-memory `TrackSector` (0x160 bytes) comes from GP4PP. These on-disk format documents were
read for field meanings. Neither gives offsets that map onto the in-memory record, so no field
was named or confirmed from them.

- **GP4Builder `.dat` structure** (Lo2k / Prblanco, f1virtual.blogspot.com, 2011-05): an overview
  only. A `.dat` holds track sectors, pitlane sectors, the CC line, track cameras, GP4Info (optional)
  and Magic Data (optional). Sectors are spaced exactly 16 ft (4.8768 m) apart and carry 6 to 12
  commands for position, orientation, width, banks, banking, kerbs and markings. It gives no byte
  offsets or flag bits. Sub-pages that may have more detail were not read: pitlane flags
  (2011-06), making a CC line (2008-03).
- **ArgDocs F1GP track format** (argtools.com, Fredrik Meyer, deduced from GP2 docs): a section
  record of 10 bytes (length in 16 ft units, curvature, height, 16-bit flags, right and left
  verge width). Flag bits: 0x1 pit entrance, 0x2 pit exit, 0x4 low kerb, 0x400/0x800 right/left
  kerb, 0x1000/0x2000 remove right/left wall, and others. A track data header, and a racing line
  of 6- or 8-byte segments (length, correction, radius).

Leads to test against accepted code (not yet done): whether the GP2-lineage section flags
(pit entrance and exit, kerbs) correspond to bits of `pitFlags` (+0x48) or `flags_0x051`, and whether
the 16 ft sector spacing matches GP4PP's `segDist` units in `CarDynamicData`.
