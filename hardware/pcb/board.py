"""Wind meter board for the shared solar case. x and y are the case's own (middle of the base = 0, 0)."""
from boardkit import Board, run
b = Board("wind_meter", "Wind meter board",
          outline=[(-14, -20), (30.4, -20, 4.5), (30.4, 20, 4.5), (-14, 20)],
          notes=["Pins as in wind_meter.ino: D6 counts the reed switch, D0 and D7 are free."])
# The radio boards' pins keep clear of the tray's two steel screw heads at (31, 15.5) and (31, -15.5): don't move them outward
b.core(xiao=(18.0, 9.6), wio=(18.0, -9.0), rot=-90, d0=None, d6="WIND", d7=None)
b.battery(plug=(-10.1, 14.0), fet=(11.6, 10.4), res=(11.8, 6.4))
b.solar(panel=(-2.0, 13.9), switch=(-6.8, 3.6), zener=(14.0, -6.4), schottky=(17.6, -6.4), zener_rot=90, schottky_rot=90)
B = "Reed switch in the mast, one closing a turn"
# A 4-pin plug, so that it can never go into the panel's or the battery's socket. Either way round is right for the switch
b.jst("J4", "XH", 4, "WIND SW", {1: "REED", 2: None, 3: None, 4: "GND"}, (-8.3, -15.2), 0, {1: "S", 4: "S"}, B)
b.res("R2", "1k", {1: "REED", 2: "WIND"}, (-9.1, -7.0), 0, block=B)
b.res("R3", "220k", {1: "+3V3", 2: "WIND"}, (-3.1, -7.0), 180, block=B)
b.cap("C3", "10nF", {1: "WIND", 2: "GND"}, (2.4, -7.0), 0, block=B)
b.radio_caps(c10u=(25.0, -7.0), c100n=(21.8, -7.0), rot10=90, rot100=90)
run(b)
