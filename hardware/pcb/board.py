"""Pet finder board. It sits between the XIAO and the LoRa board, on the XIAO's own long pins, and stands upright in the
collar's case. x and y are the board's own, from its middle, seen from the XIAO's side. The USB socket is toward +y."""
from boardkit import Board, run
b = Board("pet_finder", "Pet finder collar board", outline=[(-8.95, -10.5), (8.95, -10.5), (8.95, 10.5), (-8.95, 10.5)], radius=1.5,
          texts=[("LoRa ON THIS SIDE", 0, 9.4, {"back": True, "size": 0.8}), ("Pet finder v0.1", 0, 7.2, {"back": True, "size": 0.8}),
                 ("PROTOTYPE", 0, 5.4, {"back": True, "size": 0.8}), ("NOT TESTED", 1.4, 3.6, {"back": True, "size": 0.8})],
          notes=["Pins as in pet_finder.ino: D0 wakes the satellite receiver (LOW = rest), D6 sends to it, D7 listens.",
                 "The XIAO's long pins go on through this board into the LoRa board's sockets below: D1 to D5, D8 to D10, 3V3, GND and 5V.",
                 "D0 must NOT reach the LoRa board: cut that pin flush under this board."])
P = "Processor and radio"
b.add("U1", "boodskap:XIAO_nRF52840", "boodskap:XIAO_nRF52840_Between", "XIAO nRF52840 Sense",
      {1: "GPS_WAKE", 2: None, 3: None, 4: None, 5: None, 6: None, 7: "GPS_RX", 8: "GPS_TX", 9: None, 10: None, 11: None, 12: "+3V3", 13: "GND", 14: None, 15: "BAT+", 16: "GND"},
      (0, 0), 0, "Seeed 102010469, on two 1x7 pin headers with long pins", "XIAO Sense. The LoRa board (Wio-SX1262 for XIAO) goes on the same pins below", P)
b.radio_caps(c10u=(1.6, 9.0), c100n=(1.6, 6.8))
B = "Battery, protected against a reversed wire"
b.add("J1", "Connector_Generic:Conn_01x02", "boodskap:WiresFlat_1x02_P2.54mm", "BATTERY", {1: "BAT_IN", 2: "GND"}, (3.6, -3.6), 0, "", "2 holes for the battery's plug lead", B, bom=False)
b.add("Q1", "Transistor_FET:AO3401A", "Package_TO_SOT_SMD:SOT-23", "AO3401A", {1: "BAT_GATE", 2: "BAT+", 3: "BAT_IN"}, (1.6, 0.9), 180, "AO3401A", "P-channel MOSFET, SOT-23", B)
b.res("R1", "100k", {1: "BAT_GATE", 2: "GND"}, (3.6, 4.4), 0, block=B)
b.add("J2", "Connector_Generic:Conn_01x05", "boodskap:WiresFlat_1x05_P2.54mm", "L76K", {1: "+3V3", 2: "GND", 3: "GPS_RX", 4: "GPS_TX", 5: "GPS_WAKE"}, (0, -8.3), 0, "", "5 holes for the wires of the L76K satellite module", "Satellite receiver", bom=False)
run(b)
