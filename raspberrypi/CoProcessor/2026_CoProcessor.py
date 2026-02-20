#!/usr/bin/python3
from networktables import NetworkTables
import smbus
import time
import struct

# IP address of the NT server (hosted on the RoboRIO)
#RoboRIO_IP = "10.27.8.2"
RoboRIO_IP = "192.168.13.152"

bus = smbus.SMBus(1)
address = 0x08
cmd = 0x00

def main():
    print(f"Connecting to NetworkTables server at {RoboRIO_IP}...")
    NetworkTables.initialize(server=RoboRIO_IP)


    coProcessor = NetworkTables.getTable("coProcessor")


    # Give NT time to connect
    time.sleep(1)

    while True:

        try:   

            data = bus.read_i2c_block_data(address, cmd, 4)

            distance = struct.unpack('<f', bytes(data))[0]

            coProcessor.putNumber("Distance",distance)

            print(distance)
        except:
            print("I/O Error")

        time.sleep(0.05)


if __name__ == "__main__":
    main()