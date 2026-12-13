import sys
from pathlib import Path
from tools.etc.vsString_yaml import *


def write_bytes(path, content, row_length):
    with open(path, "w", encoding="utf-8") as out:
        for i in range(0, len(content), row_length):
            row = ", ".join(f"0x{b:02X}" for b in content[i:i + row_length])
            out.write(f"{{ {row} }},\n")


def main():
    if len(sys.argv) < 4:
        print(f"Usage: python {sys.argv[0]} <path_to_yaml> <output_data> <length>")
        print("Writes <name>.vsStringFixed.bin as given, plus <name>.vsStringFixed (C include) and <name>.h")
        sys.exit(1)

    yaml_path = Path(sys.argv[1])
    data_path = Path(sys.argv[2])

    try:
        target_len = int(sys.argv[3], 0)
    except ValueError:
        print("Error: length must be an integer", file=sys.stderr)
        sys.exit(2)

    if target_len <= 0:
        print("Error: length must be positive", file=sys.stderr)
        sys.exit(2)

    include_path = data_path.with_suffix("")
    header_path = include_path.with_name(include_path.with_suffix("").name + ".h")

    strings, offsets, enums, indices = read_yaml(yaml_path, 0)

    padded = []
    for i, s in enumerate(strings):
        blen = len(s)
        if blen > target_len:
            print(f"Error: encoded string {i} is {blen} bytes, larger than target {target_len}", file=sys.stderr)
            sys.exit(3)
        if blen < target_len:
            padded.append(s + b"\x00" * (target_len - blen))
        else:
            padded.append(s)

    header = write_binary_header(offsets)
    content = write_binary_data(data_path, bytearray(), padded)
    write_bytes(include_path, content, target_len)
    write_header(header_path, header_path.stem.replace('.', '_'), enums, indices)


if __name__ == "__main__":
    main()