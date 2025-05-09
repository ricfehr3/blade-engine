import sys

with open(sys.argv[1], 'rb') as f:
    data = f.read()

name = sys.argv[2]

with open(f'{name}.h', 'w') as f:
    f.write(f'#ifndef _{name}_H_\n')
    f.write(f'#define _{name}_H_\n')
    f.write(f'const unsigned char audio_{name}_sample[] = {{\n')
    for i in range(0, len(data), 12):
        line = ', '.join(f'0x{byte:02X}' for byte in data[i:i+12])
        f.write('    ' + line + ',\n')
    f.write('};\n')
    f.write(f'#define audio_{name}_sample_length {len(data)}\n')
    f.write('#endif\n')


