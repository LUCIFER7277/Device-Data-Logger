import os

HEADER1 = 0xAA
HEADER2 = 0x55

def calc_checksum(msg_type, length, payload):
    cs = 0
    cs ^= msg_type
    cs ^= length
    for b in payload:
        cs ^= b
    return cs

def parse_packets(file_path, log_path):
    if not os.path.exists(file_path):
        print("[ERROR] packets.bin not found. Run C generator first.")
        return

    with open(file_path, "rb") as f:
        data = f.read()

    i = 0
    packet_count = 0
    valid_count = 0

    logs = []
    logs.append("=== Packet Parsing Logs ===\n")

    while i < len(data) - 5:
        if data[i] == HEADER1 and data[i+1] == HEADER2:
            msg_type = data[i+2]
            length = data[i+3]

            payload_start = i + 4
            payload_end = payload_start + length
            checksum_index = payload_end

            if checksum_index >= len(data):
                logs.append(f"[ERROR] Incomplete packet at index {i}\n")
                break

            payload = list(data[payload_start:payload_end])
            checksum = data[checksum_index]
            expected = calc_checksum(msg_type, length, payload)

            packet_count += 1
            is_valid = (checksum == expected)
            if is_valid:
                valid_count += 1

            logs.append(
                f"Packet #{packet_count} | Type={msg_type} | Len={length} | "
                f"Checksum={checksum:02X} | Expected={expected:02X} | Valid={is_valid}\n"
            )

            i = checksum_index + 1
        else:
            i += 1

    logs.append(f"\nTotal Packets: {packet_count}\n")
    logs.append(f"Valid Packets: {valid_count}\n")
    logs.append(f"Invalid Packets: {packet_count - valid_count}\n")

    os.makedirs(os.path.dirname(log_path), exist_ok=True)
    with open(log_path, "w") as lf:
        lf.writelines(logs)

    print("[OK] Parsing complete")
    print(f"Logs saved to: {log_path}")

if __name__ == "__main__":
    parse_packets("output/packets.bin", "output/logs.txt")
