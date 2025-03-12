# MAKE A LOOK UP TABLE FOR SIN AND COS LETS FRIGGIN GO

import math

# Configuration
TABLE_SIZE = 360  # Number of entries (one for each degree, 0-359)
SCALE_FACTOR = 10000  # Scale factor to convert float to int for fixed-point

# Generate lookup table
sin_table = []
cos_table = []

for angle in range(TABLE_SIZE):
    radians = math.radians(angle)
    sin_value = int(math.sin(radians) * SCALE_FACTOR)
    cos_value = int(math.cos(radians) * SCALE_FACTOR)
    sin_table.append(sin_value)
    cos_table.append(cos_value)

# Write to a C header file
output_file = "bl_sin_cos_lookup.h"

with open(output_file, "w") as f:
    f.write("// Sine and Cosine Lookup Table\n")
    f.write(f"// Table Size: {TABLE_SIZE}\n")
    f.write(f"// Scale Factor: {SCALE_FACTOR}\n\n")

    f.write("#ifndef _BL_SIN_COS_LOOKUP_H_\n")
    f.write("#define _BL_SIN_COS_LOOKUP_H_\n\n")


    f.write(f"#include \"bl_common.h\"\n\n")

    f.write(f"#define BL_SCALE_FACTOR {SCALE_FACTOR}\n")
    f.write(f"#define BL_TABLE_SIZE {TABLE_SIZE}\n")

    f.write("// Sine Lookup Table\n")
    f.write("const bl_s32 _bl_sin_lut[BL_TABLE_SIZE] = {\n")
    f.write(",\n".join(["    " + ", ".join(map(str, sin_table[i:i+8])) for i in range(0, TABLE_SIZE, 8)]) + ",\n")
    f.write("};\n\n")

    f.write("// Cosine Lookup Table\n")
    f.write("const bl_s32 _bl_cos_lut[BL_TABLE_SIZE] = {\n")
    f.write(",\n".join(["    " + ", ".join(map(str, cos_table[i:i+8])) for i in range(0, TABLE_SIZE, 8)]) + ",\n")
    f.write("};\n\n")

    f.write("inline bl_s32 bl_sin_lut(bl_u32 degrees) { return _bl_sin_lut[degrees % BL_TABLE_SIZE]; }\n")
    f.write("inline bl_s32 bl_cos_lut(bl_u32 degrees) { return _bl_cos_lut[degrees % BL_TABLE_SIZE]; }\n")

    f.write("#endif // _BL_SIN_COS_LOOKUP_H_\n")

print(f"Lookup table written to {output_file}")
