import json
import struct

weights = [1.5, -2.25, 3.75, 42.0]
weight_bytes = struct.pack(f"<{len(weights)}f", *weights)

header_dict = {
    "test.weight": {
        "dtype": "F32",
        "shape":[4],
        "data_offsets": [0, len(weight_bytes)]
    }
}
json_bytes = json.dumps(header_dict).encode("utf-8")
padding = (8 - (len(json_bytes) % 8)) % 8
json_bytes += b" " * padding

with open("test_model.safetensors", "wb") as f:
    f.write(struct.pack("<Q", len(json_bytes)))
    f.write(json_bytes)
    f.write(weight_bytes)

print(f"Created test_model.safetensors ({8 + len(json_bytes) + len(weight_bytes)} bytes)")
