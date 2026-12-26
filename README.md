# Wind Meter

A small solar wind meter that you can print and build yourself. Three cups turn in the wind, and the meter counts the turns. It sends the wind speed and the gusts by LoRa to a [home receiver](https://github.com/boodskap/lora-receiver) or to a LoRaWAN gateway, and the receiver can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform.

![The wind meter: a three-cup rotor on a mast, beside a small case with a solar panel, both on one plate over a pole](docs/images/hero.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes. Companies are welcome to take it further: see [To make this a product](#to-make-this-a-product).
>
> Have someone qualified check the mounting before you put it up. Never mount it above a place where people walk, sit or park.

## What it does

- **Wind speed**, averaged over about ten minutes, and the **strongest gust** of about three seconds since the last report, both in km/h.
- **Tells you about strong gusts early.** A gust of 50 km/h or more is sent at once, unless a similar one was sent within the last hour.
- **Notices a lost or stuck rotor.** If the rotor stops dead in a wind of about 23 km/h or more and stays still for half an hour, or does not turn at all for three days, it reports a fault.
- **Runs on sunlight.** The switch uses almost no power, so a 500 mAh battery and a small solar panel are enough.
- **Several ways to hold the rotor.** See [If the rotor breaks or comes loose](#if-the-rotor-breaks-or-comes-loose).
- **Two ways to send.** The [LoRa Receiver](https://github.com/boodskap/lora-receiver) or a LoRaWAN gateway. You can switch later without opening the case.
- **Ready for a weather station.** The mast with its rotor works alone and [comes off with four screws](#using-the-wind-part-elsewhere).

```mermaid
flowchart LR
  F[Rotor and mast] -- switch, 2 wires --> A[Solar case]
  A -- LoRa --> R[Home receiver]
  A -. or LoRaWAN .-> G[Gateway and network server]
  R --> D[Display and web page]
  R -- home Wi-Fi --> S[Boodskap]
  G --> S
```

## Contents

[How it fits together](#how-it-fits-together) · [How it works](#how-it-works) · [If the rotor breaks](#if-the-rotor-breaks-or-comes-loose) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [Where to put it](#where-to-put-it) · [Calibration](#calibration) · [Setting it up](#setting-it-up) · [LoRaWAN](#using-a-lorawan-gateway) · [Battery](#battery-life) · [Limits](#limits-and-cautions) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it fits together

![Cutaway of the wind meter on its pole, with its parts named](docs/images/cutaway.png)

![Exploded view of the wind meter with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model and show the hand-wired version without the [circuit board](#circuit-board). Small details on the bought boards are simplified, and the small screws and cables are not shown.

## How it works

![Section through the top of the mast, with the bearings, the magnet and the switch](docs/images/inside.png)

A cup catches more wind on its hollow side than on its pointed side, so the rotor turns, anticlockwise seen from above, whichever way the wind blows. A magnet in the skirt of the rotor passes a sealed reed switch in the mast. **The switch closes once in every turn.** The program counts these closings and ignores the chatter of the contact.

Wind speed = turns in a second × the wind that passes in one turn. For this rotor we start with **1300 mm for each turn**, so one turn a second is 4.7 km/h. This is a guess from the size of the rotor. Studies of cup rotors find that the wind moves about 2.5 to 3.5 times as fast as the cups ([Sensors, 2012](https://www.mdpi.com/1424-8220/12/5/6198/html)), so the true figure could be anywhere from about 1070 to 1500. A simple computer simulation of this rotor gave about 1500 in strong wind. Until you [calibrate](#calibration) it, **the readings can be wrong by a fifth or more**.

## If the rotor breaks or comes loose

A rotor that comes off at height can hurt somebody. These features are meant to make that less likely. None of them has been tried on a real unit.

| What could happen | What is meant to prevent it |
|---|---|
| The rotor lifts off or drops | Each bearing sits against its own shoulder in the mast, one facing up and one facing down. With the bolt and nuts tight, the rotor should move neither way |
| The nut works loose | Both nuts on the bolt are locking nuts with a nylon ring. One clamps the hub between two wide washers, the other holds the bearings |
| An arm cracks | A ring joins the three cups, and it may keep hold of a cracked arm in ordinary wind. **Do not count on it in a storm:** in our computer check of an earlier rotor, the ring alone was not strong enough for 180 km/h. It cannot hold a piece that breaks off a cup |
| The plate or the pole socket breaks | A steel wire rope runs through both ends of the plate and round the pole. It holds the plate and what is screwed to it, **not the rotor** |
| The rotor comes off or jams in wind | The meter reports `sensor_fault` after about half an hour. In light wind, or if a wire breaks in a calm, it can take three days |

Until then the meter just shows no wind, so do not wait for the fault. Look at the rotor after every storm, and take the meter down once a year. Check for cracks, white marks and play in the bearings. Fit a new printed rotor when in doubt, and every two years in any case. That interval is our guess, not a tested life.

**Keep people out of the area under it.** A loose piece in strong wind can fly well to the side.

## Parts and cost

The electronics cost about **₹2,100**, plus about ₹1,100 for bearings, printing and assembly, so about **₹3,200** in all. Prices are before delivery, seen in December 2026, so check them before you order. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves many sensors.

| Part | Qty | About ₹ |
|---|---|---|
| **Electronics** | | **2,084** |
| Seeed XIAO nRF52840 with Wio-SX1262 kit, antenna included ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1 | 1,519 |
| LiPo cell 503035, 3.7 V 500 mAh, with protection board (price of a similar cell). Ask for one with the BIS mark (IS 16046) | 1 | 299 |
| Plug pair for the battery: JST SM, 2-pin, with wires ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 1 | 39 |
| Plug pairs for the panel and the switch: another type, such as JST XH, 2-pin, with wires. [They must not fit the battery's plug](#wiring) | 2 | 80 (est.) |
| Solar panel, 5 V 60 mA, 68 × 37 mm ([iFuture](https://ifuturetech.org/product/0-3w-5v-60ma-solar-panel-with-wire/)) | 1 | 75 |
| KSD9700 heat switch, 40 °C, normally closed ([iFuture](https://ifuturetech.org/product/ksd9700-250v-5a-plastic-thermostatic-temperature-switch-nc-40-c/)) | 1 | 25 |
| 1N5819 Schottky diode ([Quartz Components](https://quartzcomponents.com/products/1n5819-shottky-barrier-diode)) | 1 | 3 |
| 1N4733A zener diode, 5.1 V 1 W ([pack of 5](https://www.electroncomponents.com/5V1-Zener-Diode-1W-IN4733)) | 1 | 15 |
| Reed switch, normally open, 2 × 14 mm glass ([ElectronicsComp](https://www.electronicscomp.com/white-reed-switch-y213-214mm-normal-open)). Buy a few, because the glass breaks easily | 1 | 14 |
| Neodymium magnet, disc 5 × 3 mm ([JustKraft](https://justkraft.com/product/5mm-round-neodymium-magnet---3mm-thick---powerful-rare-earth-n35-disc-magnet---1-piece-nm5x3)) | 1 | 5 |
| Resistors 220 kΩ and 1 kΩ, capacitor 10 nF | 1 each | 10 (est.) |
| **Bearings, printing and assembly** | | **1,095 (mostly est.)** |
| Ball bearings 625ZZ, 5 × 16 × 5 mm ([pack of 4](https://flipkart.com/rpi-shop-625zz-5mm-x-16mm-5mm-double-shielded-miniature-ball-bearing-3d-printers-robotics-diy-projects-pack-4-pcs-wheel-bearing/p/itmf582f1d55cccc)) | 2 | 145 |
| ASA filament, about 460 g, at ₹850 to ₹1,100 a kg, and 1 g of PETG | | 450 |
| Stainless steel for the rotor: M5 × 60 mm hex bolt threaded all the way, 2 M5 locking nuts (5 mm high), 2 washers 5.3 × 15 mm | | 60 |
| Other stainless screws: [see below](#screws) | | 160 |
| Steel wire rope, 2 mm, about 1 m, with 2 clamps | | 80 |
| Two-wire cable, about 50 cm; cable ties; neutral-cure silicone; epoxy; foam tape; heat-shrink; for the circuit board also Kapton tape and a soft foam pad, 7 mm thick | | 200 |

A 1 inch steel pipe (33.7 mm outside) for the pole is extra.

### Screws

| Screw | Qty | Where |
|---|---|---|
| **M2.5 × 14 mm**, pan head, self-tapping | 4 | Mast, from below the plate. Shorter ones may pull out in a storm |
| M2.5 × 10 mm, pan head, self-tapping | 4 | Case base, from below the plate. Longer ones would come through into the battery's space |
| **M2.5 × 14 mm**, pan head, self-tapping | 3 | Tray to case base. Shorter ones hardly reach into the base |
| M2.5 × 10 mm, pan head, self-tapping | 4 | Hood to case base |
| M2.5 × 12 mm countersunk, with nuts | 4 | Sunshade to hood, through the spacers |
| M4 × 30 mm countersunk, with locking nuts | 4 | Pole socket to plate |
| M4 × 50 mm with a locking nut | 1 | Through the pole socket and the pipe |

## Printing

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up, and by our check none needs supports. The three `all_printed_parts` 3MF files in [`hardware`](hardware) are ready-arranged plates for a 256 mm bed. [The STEP file](hardware/wind_meter.step) is there for changes in CAD, and [`hardware/source`](hardware/source) has the design in text form.

| File | Copies | Material | |
|---|---|---|---|
| `rotor` | 1 | ASA | **Solid: 4 walls, 100% infill.** Prints with the flat top on the bed, 184 mm across. Do not use a rotor with gaps, warping or poorly bonded layers, and [pull-test each one](#test-every-print-by-pulling-it) |
| `mast` | 1 | ASA | **Solid: 6 walls, 100% infill** |
| `carrier_plate` | 1 | ASA | **Solid: 6 walls, 100% infill.** 183 mm long |
| `pole_socket` | 1 | ASA | **Solid: 6 walls, 100% infill** |
| `case_base`, `tray`, `hood`, `sunshade`, `wire_sleeve` | 1 each | ASA | The solar case, shared with other sensors. 4 walls, 30% infill |
| `spacer_print_4` | 4 | ASA | Print solid |
| `bearing_spacer` | 1 | PETG | Print solid. Its length matters: 24.2 mm |

Use a 0.4 mm nozzle and 0.2 mm layers. Use dry ASA for the four solid parts, not PETG or PLA, which are weaker in the heat. Print in a closed printer, so that the layers bond well.

## Wiring

The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Panel +, through its plug | Heat switch, first leg |
| Heat switch, second leg | 1N5819, plain end |
| Heat switch, second leg | 1N4733A zener, striped end |
| 1N5819, striped end | XIAO 5V |
| 1N4733A zener, plain end | GND |
| Panel −, through its plug | GND |
| Battery +, through the plug | XIAO BAT+ pad |
| Battery −, through the plug | XIAO BAT− pad |
| 220 kΩ | Between 3V3 and D6 |
| 10 nF | Between D6 and GND |
| 1 kΩ | Between D6 and the reed switch's first wire, through its plug |
| Reed switch's second wire, through its plug | GND |

The reed switch works either way round. The radio board uses D1 to D5 and D8 to D10, so leave those free. The BAT pads are under the XIAO: solder that lead before the radio board covers them.

**Why three plugs?** With them, all soldering is finished before the battery comes near. The three must not fit each other. Use another type than the battery's for the panel and the switch, and swap the sides between those two: for example, the board gets the socket half for the panel and the pin half for the switch. Mark each pair.

> [!CAUTION]
> **Check the battery's plus and minus with a meter before you plug it in.** JST plugs are sold with either wire order, and a wrong one can destroy the board. If you must change a cell's plug, cut and solder **one wire at a time**, because the two bare ends must never touch.

## Circuit board

The pictures of the board are [at the top of this page](#wind-meter).

The board replaces the wiring above, 44 × 40 mm in size. The radio boards are the same bought ones, and the program does not change. It also has a transistor that is meant to protect the XIAO from a battery with plus and minus swapped.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it. Measure your own LoRa kit first: the height of its sockets (8.5 mm) is our guess.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/wind_meter_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**Files** in [`hardware/pcb`](hardware/pcb): the KiCad 9 project, a 3D model, and in `fabrication` the files for the board maker (`wind_meter_gerbers.zip`), the parts list, the placement file, the [schematic](hardware/pcb/fabrication/wind_meter_schematic.pdf) and an assembly drawing. The parts list has no shop numbers yet, so whoever orders must fill them in and check each part's direction.

**To order:** 2 layers, 1.6 mm thick, lead-free finish. The board maker can fit the small parts. The sockets, pins and radio boards are soldered by hand. The board and its parts are not in the cost above.

| Socket on the board | What goes in |
|---|---|
| BATTERY, JST PH 2-pin | The battery. Nothing else may use this type |
| SOLAR, JST XH 2-pin | The panel |
| HEAT SW, JST XH 3-pin | The heat switch, on the two outer pins, either way round |
| WIND SW, JST XH 4-pin | The switch in the mast, on the two outer pins marked S, either way round |

**Putting it together**

1. Solder the small parts, then the sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on with the wires through the two inner holes. Check that the wires touch nothing else, solder the 14 pins and then the two wires, and cut them short.
3. Solder two 1 × 7 pin rows for the LoRa board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Before the battery comes near, check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. First power it from USB only, without the battery, and load the program. **Check the battery's plus and minus with a meter** before you plug it in, without USB.

**In the case**

1. Cut all pins under the board to 2 mm or less, and stick insulating (Kapton) tape over the steel screw heads on the tray. Two of them are under or beside the board.
2. Lay the board on the tray on 2.5 mm thick foam tape that does not conduct. The cable tie slots are not made for this board.
3. Stick a soft foam pad, about 10 × 12 mm and 7 mm thick, on the flat top of the LoRa board, between its two rows of pin tips and at the end away from its button. The closed hood then presses the board down. The gap there is 5.7 mm in the 3D model. Measure yours, and take foam that is 1 to 1.5 mm thicker.

The board needs the present hood, which is 38.4 mm high as printed. Hoods from before 25 December 2026, 23:00 India time, are 3 mm lower and too small. In the [assembly](#assembly) below, the board takes the place of the hand wiring in step 10, and the foam pad goes on before you close the hood in step 16.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/wind_meter`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly. Do that too when the solar panel is plugged in: to save power the sensor turns its USB part off in the sun, and looks for a computer only every ten minutes. Or unplug the panel first.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

## Assembly

### Test every print by pulling it

A bad print can look good. Do this with every new rotor and mast before you build them in. Do it near the floor, wear eye protection, and stand to the side, because a part may snap.

- **Rotor:** hold it by the M5 bolt and its two wide washers. Put a broad strap or a padded hook inside a cup, against its outer wall, and pull straight outward with **36 kg** on a luggage scale. Do the same with the other two cups.
- **Mast:** screw it to the plate, hold the plate firmly, and pull sideways at the height of the upper bearing with **8.5 kg**, in four directions.

Throw the part away if it cracks, creaks or shows white marks. The figures are the storm load from our calculation, raised to make up for heat and shaking. Nobody has tried them on a real part yet, so test some spare parts until they break before you rely on them.

### The mast and the rotor

1. Clean the two bearing seats in the mast. The bearings should go in with a firm push. If one drops in, print the mast again with a smaller seat (`bearing_d` in the design's source).
2. Solder the cable to the reed switch. Hold the wire with pliers between the glass and any bend, because the glass cracks easily. Insulate both ends.
3. Lay the switch upright in the window near the top of the mast, with the cable going down inside the wall into the hollow. Hold it with tape for now.
4. Glue the magnet into the small pocket under the rotor's skirt with epoxy, level with the plastic, and let it set. Which side faces out does not matter.
5. Push the bolt with one wide washer through the rotor from above. Put the second washer and one locking nut on from below, and tighten it until the hub is held firmly. The plastic settles, so tighten it once more a day later, before you go on.
6. Press the upper bearing into the top of the mast. Lower the bolt through it.
7. From below, slide the printed bearing spacer over the bolt, then press the lower bearing in, then add the second locking nut. You need an 8 mm socket on a long extension, because the nut sits about 95 mm up inside the mast. Tighten it only until the rotor is held and **still spins freely**. The design leaves about 0.2 mm of play, which you can barely feel. Do not tighten that away, because it would press on the bearings. At least one full thread must show below the nut.
8. **Pull the rotor up hard, and push it from side to side.** Anything more than that barely felt play is wrong: find out why before you go on.
9. Join a multimeter to the cable and turn the rotor slowly. The switch must **close once in every full turn, and only once**. If it closes twice or never, move the switch a little up or down. Only then fill the window with silicone, level with the mast, and check that the skirt does not touch it.

### The boards and the case

> [!WARNING]
> **Keep the battery in another place until step 15.** Heat or a slipped iron can set a lithium cell on fire. All soldering comes first.

10. If you use the [circuit board](#circuit-board), prepare it and the tray as described there. Otherwise strap both radio boards to the tray with a cable tie through the slots right beside them, and do all the wiring there. The slots at the other end of the tray are blocked by the battery bay's wall, so hold anything there with foam tape. Solder on the boards' halves of the three plugs, and the heat switch on wires long enough to reach the battery.
11. Screw the sunshade to the hood through the spacers with the four M2.5 × 12 mm screws and their nuts, and bond in the panel. Lead its wires through the wire sleeve into the hood and solder on their plug. Seal the panel's edge, the sleeve and the screws with silicone. Stick the LoRa antenna flat inside the hood's long wall.

### Together

12. Bolt the pole socket under the carrier plate with the four countersunk M4 bolts first: the units cover them later. Put the wire rope through the two small holes under the case's place, so that it lies in the groove on top and both ends hang down.
13. From below, screw the mast to the plate with four **M2.5 × 14 mm** screws and the empty case base with four **M2.5 × 10 mm** screws. The mast stands at the end with the two rope eyes.
14. Lead the switch's cable down through the plate, tie it to the slots so that it hangs in a small loop, and take it up through the hole under the case. Rain then drips off the loop. Solder its plug on, check with a meter that the switch still closes once a turn, and seal the case's hole with silicone.
15. **Put the soldering iron away.** Now tape the battery into the case base with the heat switch touching it, and leave it unplugged. Screw the tray over them with the three **M2.5 × 14 mm** screws. No wire may be pinched.
16. Check the battery's plus and minus once more with a meter. Plug in the switch, then the panel, then the battery, lay the plugs beside the radio, and close the hood with four M2.5 × 10 mm screws. If the plugs do not leave room for the hood to close easily, shorten the wires, with the battery out again, instead of forcing it.
17. **Test it on the table.** Turn the rotor by hand at about one turn a second for ten minutes. The next reports should show about 4.7 km/h.
18. Drill the pipe 4.5 mm for the M4 bolt that goes through the pole socket, so that the meter can neither turn nor lift off.
19. Take one end of the wire rope up through one of the eyes behind the mast and down through the other. Then lead both ends round the pole **below a fixed collar or bracket**, so that the rope cannot slip off the top, and join them with two clamps. Keep it clear of the rotor.

## Where to put it

- **Not above people**, paths, seats or cars, and out of children's reach.
- **High and open.** Weather services measure at 10 m above open ground, with every obstacle at least ten times its height away ([KNMI](https://www.knmi.nl/research/observations-data-technology/projects/potential-wind)). A garden or a roof will not reach that, so your readings will be lower or more restless than the forecast's. They are still useful to compare one day with another.
- **On a roof**, set the pole as high above the roof as you can hold it firmly. Wind speeds up and swirls just above a roof.
- **Upright.** Check the pole with a spirit level both ways.
- **Panel toward the midday sun**, rotor behind it. In India that means the panel to the south.
- **A firm pole.** Fix it at two points, with **no more than 2 m of pipe standing free** above the upper one. By our calculation, 3 m of free pipe comes close to bending for good at 180 km/h, and 4 m is too much. That is for ordinary steel pipe, and it does not check the brackets or the wall.
- **Listen for buzzing.** At some wind speed, perhaps around 80 km/h, the mast may start to shake in step with the rotor. If it buzzes or shakes, take it down and shorten or stiffen the pole.
- **Work at height is dangerous.** Do it on a calm, dry day with a second person.
- **Power lines can kill.** Keep every power line farther away than the whole length of the pole plus 3 m, so that the pole cannot reach one even if it falls or slips while you raise it.

## Calibration

Do this before you trust the numbers. You need a good anemometer to compare with. A tested handheld one will do.

1. Hold the other anemometer beside the rotor at the same height, about half a metre away across the wind.
2. Choose a steady wind of 15 km/h or more. Note its average over ten minutes, and then the meter's `wind_speed_kmh`.
3. New `wind_mm_per_turn` = old value × the other anemometer's speed ÷ the meter's speed. For example, 1300 × 21.3 ÷ 19.5 = 1420.
4. Repeat on days with stronger wind, and take the average.

A car is a rougher way: hold the meter well above the roof on a private, empty road with no wind, drive both ways at a steady speed, and take the average. Somebody else must drive.

In light wind the rotor turns slower than this simple sum says, and below some 2 to 3 m/s (7 to 11 km/h) it may not start at all. This is a calculation for bearings with grease. Washing out the grease and using a drop of light oil helps, but the bearings then need oil every year.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The wind meter has its own card there.
2. Open the card's settings and give it a name. These settings belong to the meter:

| Setting | At first | What it does |
|---|---|---|
| **Wind for one turn** (`wind_mm_per_turn`) | 1300 | Millimetres of wind that pass in one turn, 100 to 20000. See [Calibration](#calibration) |
| **Time between readings** (`period_s`) | 600 s | How often it reports |

It reports:

| Name | Meaning |
|---|---|
| `wind_speed_kmh` | Average wind of about the last ten minutes |
| `wind_gust_kmh` | Strongest gust of about three seconds since the last report |
| `sensor_fault` | The rotor stopped dead in wind, or did not turn for three days: look at it |
| `temperature_c` | Inside the case, **not the air**. The sun heats it |
| `battery_mv`, `charging`, `battery_low` | Its battery |

To be warned of strong wind, set a limit for the gust on the receiver.

### Settings over USB

Connect the sensor by USB and open the Arduino IDE's Serial Monitor at any speed, with line ending "New Line". Type `help` for the commands and `show` for the settings, for example `set wind_mm_per_turn 1420`. Close the Serial Monitor and the sensor starts again with them.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The home receiver is not a LoRaWAN gateway. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there.

1. Connect the sensor by USB as [above](#settings-over-usb) and type `show` to see its DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks. It gives the same names as the table above.
3. To pass readings on to Boodskap, follow the LoRaWAN steps in your Boodskap Space.

A sensor that has its keys can also be moved from the receiver's web page. If it cannot join in six tries, it comes back to the receiver by itself.

Settings can be changed with a downlink on port 1. The meter takes it after its next reading.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"period_minutes": 15}` | `00 01 88 0E` | Minutes between readings, 1 to 720 |
| `{"wind_mm_per_turn": 1420}` | `00 1D 98 16` | 1420 mm of wind for one turn |
| `{"link": "receiver"}` | `02` | Go back to the home receiver |

The meter keeps within 30 seconds of sending a day, which is The Things Network's fair use limit. On a slow link it therefore reports less often than you asked, and an early gust report may have to wait.

## Battery life

**These are estimates. Nothing has been measured.** With the home receiver the meter should use about 4 mAh a day. The switch adds up to 0.36 mAh a day, if the rotor stops where the switch is closed. A 500 mAh cell would then last **roughly three months without any sun**. The panel should refill a day's use in well under an hour of good sun. LoRaWAN over a long distance and many gust reports use more. Below 3.55 V it reports only once an hour.

## Using the wind part elsewhere

The mast, rotor and switch form a unit of their own, meant to go on a weather station too. It needs only two wires, which come out below, and four M2.5 screws from below, in a rectangle of 30 × 32 mm. That is the same pattern as the solar case and the [rain gauge](https://github.com/boodskap/rain-gauge)'s rain part. Leave a hole for the cable under the middle of the mast, and keep other parts below the cups and at least 100 mm from the bolt. In the program, [`wind_math.h`](firmware/wind_meter/wind_math.h) does all the counting and uses no Arduino code.

## Limits and cautions

- **Not for safety decisions**, such as cranes, scaffolding, drones, boats or storm warnings, and not for official records or insurance claims. Reports can get lost, and an uncalibrated reading can be far off.
- **Strength is only a calculation, not a physical test.** We simulated the four printed parts that carry load, solid and in ASA at 60 °C. "Gust" is a brief gust of 180 km/h, and "storm" is three hours at 120 km/h. Both include an allowance for shaking, which takes away half of the strength, or 60% for the rotor. We aimed for at least 2.

  | Part | Gust, times the strength needed | Storm, times the strength needed |
  |---|---|---|
  | Rotor, spinning at its fastest | 2.3 | 2.5 |
  | Mast | 2.7 | 2.6 |
  | Carrier plate | 2.7 | 2.6 |
  | Pole socket | 3.1 | 3.0 |

  A push of 100 N (about 10 kg) on the case, from three directions, gave at least 2.5 for the plate and 4.2 for the pole socket.

  These are for a typical good print. In the same check **a poor print of any of the four would break in the gust**, which is why we ask for the [pull test](#test-every-print-by-pulling-it). The screws, bolts, bearings and wire rope were not simulated, nor was damage from years of shaking, sun and turning. If a cyclone is forecast, take the meter down beforehand.
- **Starting in light wind** was only simulated. An earlier shape of this rotor could stay stuck at some angles even in strong wind. The present one started from all the angles we tried, at 18 km/h.
- **Keep fingers, hair and cables away** from the turning rotor.
- **Lightning.** A metal pole in an open place can attract it. Do not make it the highest point near a house, ask an electrician about earthing, and stay away from it in a storm.
- **The switch wears.** In light wind it closes some 30 to 60 million times a year, so it may need replacing after a few years.
- **Dust, insects and salt** make the bearings stiff, and the meter then reads low. Listen to it and spin it by hand once a year.
- **Ice and hail** can stop or break the rotor.
- **Magnets are dangerous if swallowed.** Keep them away from children.
- **Battery.** Do not use a swollen, dented or unprotected cell. The heat switch acts only on solar charging, not on USB charging.
- **The case** sheds rain but is not sealed against standing water.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but anybody in range can read them. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the wind meter and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 360 x 305 x 115 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This design is free to take and improve. What we would do next:

**Test what is untested**

- Calibration in a wind tunnel, from the lowest wind that turns the rotor up to storm speed, with several printed rotors.
- Spin rotors faster and faster behind a shield until they break, new ones and ones that spent a year in the sun, and set the rotor's life from that.
- Shaking: whether the mast, plate and pole ring at a speed that the rotor reaches in ordinary wind.
- Whether the ring keeps hold of a cracked arm and up to what wind, and make it strong enough for a storm. Whether the locking nut stays tight, and the wire rope catches the unit.
- Whether the switch closes exactly once in a turn, hot and cold, at every speed.
- Radio range, battery life, rain and dust tightness on real units.

**Improve**

- Mould the rotor in one piece from a glass-filled, sun-proof plastic, and balance it.
- Use stainless or ceramic bearings with a better seal against dust.
- Replace the reed switch by a low-power magnetic sensor chip that does not wear, with several magnets for quicker and finer gusts.
- Correct the reading in light wind from a measured curve, and store each unit's own calibration.
- Report a missing rotor sooner, for example by comparing with other stations nearby.
- Build and test the [circuit board](#circuit-board). The next step is one board with its own certified radio module instead of the two bought ones.
- Seal the case with a gasket and a vent.
- Give every unit its own radio key at the factory.

**Standards and approvals to look at** (named as a starting point, we have not checked the design against them)

- Wind measurement: WMO Guide No. 8, ISO 17713-1 for testing rotating anemometers in a wind tunnel, and IEC 61400-12-1, whose annexes sort cup anemometers into classes.
- Wind load on the mounting: IS 875 Part 3 in India.
- Radio: equipment type approval (WPC ETA) in India, CE under the Radio Equipment Directive in Europe, FCC in the United States.
- Battery: IEC 62133-2 (IS 16046 in India) and UN 38.3 for transport.
- Case: IEC 60529 for the IP rating.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/wind_meter`](firmware/wind_meter) | The program. `wind_meter.ino` and `wind_math.h` are about wind. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the design's source with its strength tests, and the [circuit board](hardware/pcb) |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.
