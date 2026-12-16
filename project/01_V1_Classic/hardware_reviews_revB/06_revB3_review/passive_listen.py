
import serial, serial.tools.list_ports, time, sys
ports = [(p.device, p.description, p.hwid) for p in serial.tools.list_ports.comports()]
print("PORTS", ports)
if not any(p[0] == "COM7" for p in ports):
    sys.exit(0)
s = serial.Serial()
s.port = "COM7"
s.baudrate = 115200
s.timeout = 0.2
s.dtr = False
s.rts = False
s.open()
t0 = time.time()
buf = b""
while time.time() - t0 < 10:
    buf += s.read(512)
s.close()
print("BYTES", len(buf))
print(buf[:1500].decode("latin-1", "replace"))
