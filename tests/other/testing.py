import socket, struct, time

sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
for seq in range(100):
    payload = b"ping"
    hdr = struct.pack("<IIQH", 0x9F821092, seq, time.time_ns(), len(payload))
    s = sum(hdr) + sum(payload)
    while s >> 16:
        s = (s & 0xFFFF) + (s >> 16)
    checksum = (~s) & 0xFFFF
    pkt = hdr + struct.pack("<H", checksum) + payload.ljust(256, b"\x00")
    sock.sendto(pkt, ("127.0.0.1", 9000))