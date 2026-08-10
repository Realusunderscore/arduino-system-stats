import time
import psutil
import serial
import serial.tools.list_ports

BAUD_RATE = 115200
POLL_INTERVAL = 0.5


def find_arduino():
    ports = serial.tools.list_ports.comports()

    for port in ports:
        description = (port.description or "").lower()
        manufacturer = (port.manufacturer or "").lower()

        if (
            "arduino" in description
            or "arduino" in manufacturer
            or "ch340" in description
            or "ch341" in description
            or "usb serial" in description
            or "usb-serial" in description
        ):
            return port.device

    return None


port = find_arduino()

if port is None:
    print("Arduino not found.")
    input("Press Enter to exit...")
    raise SystemExit

print(f"Arduino found on {port}")

try:
    arduino = serial.Serial(
        port,
        BAUD_RATE,
        timeout=1,
        write_timeout=1
    )

    time.sleep(2)

    print("Arduino connected.")
    print("Monitoring CPU, RAM and network...")

    last_net = psutil.net_io_counters()
    last_time = time.time()

    while True:
        cpu = psutil.cpu_percent(interval=POLL_INTERVAL)
        ram = psutil.virtual_memory().percent

        current_net = psutil.net_io_counters()
        current_time = time.time()

        elapsed = current_time - last_time

        upload_mbps = (
            (current_net.bytes_sent - last_net.bytes_sent)
            * 8 / elapsed / 1_000_000
        )

        download_mbps = (
            (current_net.bytes_recv - last_net.bytes_recv)
            * 8 / elapsed / 1_000_000
        )

        data = f"{cpu:.1f},{ram:.1f},{upload_mbps:.1f},{download_mbps:.1f}\n"

        arduino.write(data.encode())
        arduino.flush()

        print(
            f"CPU: {cpu:.1f}% | "
            f"RAM: {ram:.1f}% | "
            f"UP: {upload_mbps:.1f} Mb/s | "
            f"DOWN: {download_mbps:.1f} Mb/s"
        )

        last_net = current_net
        last_time = current_time

except KeyboardInterrupt:
    print("\nStopping...")

except (serial.SerialException, OSError) as e:
    print(f"\nArduino disconnected: {e}")

finally:
    try:
        arduino.close()
    except:
        pass