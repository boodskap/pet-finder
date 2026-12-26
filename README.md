# Pet Finder Collar

A collar unit for a dog that finds its own position by satellite and sends it over long-range radio, with no phone subscription. It reports to a [home receiver](https://github.com/boodskap/lora-receiver) or a LoRaWAN gateway. You can print and build it yourself.

![The unit on a collar, around a stand-in for the pet's neck](docs/images/collar.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!IMPORTANT]
> **For pets of 10 kg or more, never for following people.** It is too heavy for cats and small dogs. Putting a tracker on a person without their consent can be a crime.
>
> **It only works inside your receiver's range.** A pet that runs further away sends nothing that you can hear. Keep the name tag and the microchip.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.
>
> Ask your vet before a pet wears it.

## What it does

- **Tells you where the pet is,** every 10 minutes at first, with latitude, longitude and how old that position is.
- **Saves power by feeling movement.** The satellite receiver rests while the pet does.
- **Keeps the last position.** If the pet goes under a roof, you still see where it was last found under the sky, and for how long it may be out of date.
- **Can report every minute** when a pet is missing and still in range.
- **Breaks away.** The collar's buckle has to pull open if it catches on something.
- **Runs about 2 to 3 weeks on a charge.** That is [worked out, not measured](#battery-life).
- **Charges with any USB-C cable and charger,** after you take it off the pet.
- **Home receiver or LoRaWAN.** Each collar can use either, and you can switch it later without opening it. Both can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform.

```mermaid
flowchart LR
  S[Satellites] --> A[Pet collar]
  A -- LoRa --> R[Home receiver]
  A -- LoRaWAN --> G[Gateway and network server]
  R --> D[Position on display and web page]
  R -- home Wi-Fi --> B[Boodskap]
  G --> B
```

There is no solar panel: it would be small, shaded by fur and easy to bite.

## Contents

[Which pets it suits](#which-pets-it-suits) · [How far it reaches](#how-far-it-reaches) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [Fitting the collar](#fitting-the-collar) · [Using it](#using-it) · [How it decides](#how-it-decides) · [Battery life](#battery-life) · [LoRaWAN](#using-a-lorawan-gateway) · [Limits and cautions](#limits-and-cautions) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it fits together

![Cutaway of the unit on a collar, with every part named](docs/images/cutaway.png)

![Exploded view with every part named](docs/images/exploded.png)

The collar strap runs between the base and the clamp, so a pull goes along the strap and not through the electronics. The battery lies behind the outer wall and a second wall, away from the USB opening. The pictures are drawn from the 3D model. The radio boards stand on edge with [our circuit board](#circuit-board) between them. Small details on the bought boards are simplified, and the buckle and the wires are left out.

## Which pets it suits

**The smallest animal is 10 kg.** The unit should weigh about 130 g with its collar, which is worked out from the model and not weighed. That is 1.3% of a 10 kg dog.

- [A study of cats in 2015](https://doi.org/10.1071/WR14160) advised that a collar stay at or below 2% of body weight. We found no such study for dogs, so we use the same limit.
- **Weigh your finished collar.** If it is more than 2% of the pet's weight, do not use it on that pet.
- The unit is 74 × 43 × 32 mm. On a short or thin neck it can be in the way even if the weight is fine.
- It is not for puppies that are still growing, for pets with neck, skin or breathing problems, or for pets that live or play with others that chew collars.

## How far it reaches

**Outside the receiver's range there is no position at all.** This is the biggest difference from a tracker with a SIM card.

- Nobody has measured the range. A collar is a hard case for radio: the antenna is small, it sits low, and the animal's body blocks one side. Buildings, hills and wet trees shorten it further.
- Expect it to cover the house, the garden and some streets around it, not a town. **Walk your own area with the collar in your hand,** or use the [range tester](https://github.com/boodskap/range-tester), to learn where it stops.
- Put the receiver high up, near a window. LoRaWAN gateways of others may cover more, if there are any near you.
- **If the pet is missing,** go to the last position with the receiver on a power bank. The collar keeps sending, and the receiver hears it again when you come near. The receiver's own web page works without the home Wi-Fi if you join the receiver's network.

A satellite position is good to a few metres in the open. Between tall buildings or under trees it can be tens of metres off. Under a roof there is usually none.

## Parts and cost

One collar costs about **₹4,400** in parts, plus about ₹500 for the case and assembly materials, before delivery. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves many sensors. Prices were seen in December 2026, and those marked "est." are estimates. Some shops add tax at checkout.

| Part | Qty | About ₹ |
|---|---|---|
| **Electronics and collar** | | **4,400** |
| Seeed XIAO nRF52840 **Sense** ([DigiKey India](https://www.digikey.in/en/products/detail/seeed-technology-co-ltd/102010469/16652896)) | 1 | 1,490 |
| Seeed L76K GNSS module for XIAO, with its antenna (109100021, [Evelta](https://evelta.com/l76k-gnss-module-for-xiao-seeed-studio/); price seen at DigiKey India and Electropi) | 1 | 1,810 |
| Seeed Wio-SX1262 for XIAO, LoRa radio ([Evelta](https://evelta.com/wio-sx1262-lora-module-for-xiao-seeed-studio)) | 1 | 617 |
| LiPo cell 503035, 3.7 V 500 mAh, with protection board | 1 | 200 (est.) |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 1 | 39 |
| Nylon collar, 20 mm wide, with a **breakaway** (safety) buckle, sized for your pet | 1 | 250 (est.) |
| **Case and assembly** | | **500 (est.)** |
| Polycarbonate (PC) filament, about 65 g, and TPU 95A filament, about 2 g | | 250 |
| M2.5 × 14 mm pan head screws, stainless steel | 4 | 20 |
| Foam tape in 1 mm and 3 mm, epoxy, thin wire, heat-shrink | | 230 |

- **It must be the Sense version.** The plain XIAO nRF52840 has no accelerometer.
- The L76K module was out of stock at DigiKey India when we looked. Check stock before you order the rest.
- Check that a thin LoRa antenna for 865 MHz and pin headers come with the boards. If not, add about ₹150 (est.).
- **Use the protected 500 mAh cell of this size.** A larger one does not fit and takes away the room that a cell needs to swell.

The [circuit board](#circuit-board) is optional and not in these prices. It needs two 1×7 pin headers with **long pins**, at least 8 mm below the black part, and four small parts from its [parts list](hardware/pcb/fabrication/pet_finder_parts_list.csv).

You also need a soldering iron, a multimeter, a kitchen scale, a luggage scale, a USB-C cable and a USB charger.

## Printing

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up, and none needs supports. The two 3MF files hold whole plates, one for each material. [The STEP file](hardware/pet_finder.step) and [the parametric source](hardware/source) are there for changes.

| File | Copies | Material | How |
|---|---|---|---|
| `shell`, `base`, `clamp` | 1 each | **PC** | 0.2 mm layers, 6 walls, **100% infill** |
| `gasket`, `usb_plug` | 1 each | TPU 95A | 0.2 mm layers, 100% infill |

- **Do not use PLA or PETG for the hard parts.** PLA softens in a hot car. Our first versions in PETG failed the simulated bite.
- PC needs a hot nozzle, usually a closed printer, dry filament and fresh air in the room. Follow the filament maker's instructions.
- **Layers that do not stick well are the weak point.** Print a spare shell and squeeze it hard in a vice, in a bag and with eye protection on. Print again if it splits between layers.
- Smooth every edge that can touch the pet.
- **Do not use print files from the first version (22:55 India time on 25 December 2026).** Their USB opening was in the wrong place. The shell, base, seal, clamp and plug have all changed: print them as one set.

## Wiring

The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Battery +, through the plug | XIAO BAT+ pad |
| Battery −, through the plug | XIAO BAT− pad |
| XIAO 3V3 | L76K 3V3 |
| XIAO GND | L76K GND |
| XIAO D6 | L76K RX |
| XIAO D7 | L76K TX |
| XIAO D0, **with its pin cut** | L76K WUP |
| Wio-SX1262 | plugs onto the XIAO's two pin rows, except D0 |
| LoRa antenna | the small round socket on the Wio-SX1262 |
| Satellite antenna | the small round socket marked ANT on the L76K |

1. The BAT pads are under the XIAO: solder that lead before the radio board covers them.
2. **Cut the XIAO's D0 pin** so that it does not enter the radio board, and solder the D0 wire to the XIAO. The radio board has a 10 kΩ resistor there that would use about 8 mAh a day.
3. **Check it with a meter,** with no battery and no USB. Between D0 and 3V3 it must not read about 10 kΩ. If it does, D0 still touches the radio board.
4. Do not solder pin sockets to the L76K module: with them it is too thick for the case. Solder the five wires straight to it. Leave its 5V and RST free.

## Circuit board

The pictures of the board are [at the top of this page](#pet-finder-collar).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. It measures 18 × 21 mm and **sits between the XIAO and the LoRa board**, because the case has no room for them side by side. The XIAO's long pins go through it and on into the LoRa board's sockets. The board adds protection against a battery that is connected the wrong way round, and two capacitors.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/pet_finder_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**To order it,** send [the Gerber files](hardware/pcb/fabrication/pet_finder_gerbers.zip) to a board maker: 2 layers, 1.6 mm, lead-free finish. The [schematic](hardware/pcb/fabrication/pet_finder_schematic.pdf), [assembly drawing](hardware/pcb/fabrication/pet_finder_assembly_drawing.pdf), [parts list](hardware/pcb/fabrication/pet_finder_parts_list.csv) and [placement file](hardware/pcb/fabrication/pet_finder_placement.csv) are beside it, and [`hardware/pcb`](hardware/pcb) opens in KiCad 9. Measure your LoRa board's sockets first: we assumed 8.5 mm.

**To build it,** in this order:

1. Solder the four small parts on the top side, or have the board maker do it.
2. Put the wires in **from the LoRa side** and solder them on the top side: the five to the L76K (3V3, GND, RX, TX, WUP) and the two of the battery's plug lead (BATTERY + and −). Cut the ends to 1.5 mm or less, because the XIAO comes above them.
3. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down.
4. Put the XIAO on the top side with its long pins, its USB socket at the end marked USB and the BAT wires through the two inner holes. Check that nothing touches, then solder all pins and the two wires.
5. **Cut the D0 pin flush under the board** (the square hole beside "D0 CUT"), and stick a piece of Kapton tape over it. Leave all other pins long.
6. Plug the LoRa board on from below, with its button at the USB end. All seven pins of the one row and six of the other must go into the sockets.
7. Before the battery goes anywhere near, check with a meter that BATTERY + and −, 3V3 and GND, and 5V and GND are not joined, and that D0 to 3V3 does not read about 10 kΩ.
8. Give it power from USB first, without the battery. Then check the battery's polarity with a meter and plug it in, without USB. The protection does not replace this check.

The case below fits both ways of building.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit both antennas before you power it.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/pet_finder`, choose **Seeed XIAO nRF52840 Sense**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your collar. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

The green light blinks once when the radio works. Five red blinks mean that the radio was not found. The receiver needs the version from 25 December 2026 or later to know this product.

## Assembly

Test everything on the table first: load the program, take the parts outside, and see a position on the receiver's web page. **Finish all soldering before the battery goes near the case.**

1. Put the XIAO and its LoRa board **on edge** into the small room of the shell, with the USB-C socket in the upright opening and the LoRa board against the printed stop. Fill the gaps with foam tape, also on the XIAO's side, so that nothing can move. Without our circuit board, put about 3 mm more foam behind the LoRa board. **Try a cable before you fix it.**
2. Stick the satellite antenna flat under the roof of the large room, with its receiving side (plain ceramic or plastic, not the metal side) towards the roof. Nothing of metal may lie between it and the roof.
3. Stick the L76K module upright against the end wall, and the LoRa antenna along the long side wall, away from the battery.
4. Lead the wires through the gate in the middle wall. No wire may lie where a wall or a screw comes down.
5. Check the battery's + and − with a meter against the plug on the board. If they are swapped, change the plug **one wire at a time**, so that the two never touch.
6. Stick the battery flat on the base between the two bars, with thin foam tape. It must drop in without force: if your cell is wider than 30 mm, change `in_w` in the source first. Never press, bend or pierce it. There must be free space above it.
7. Plug the battery in. Lay the seal on the shell and close it with the base.
8. Lay the collar strap in the clamp's channel, with the buckle outside the case and free to open. Put the clamp on and tighten the four screws from the neck side, a little at a time, until the seal is just pressed. Every screw head must lie below the surface.
9. Glue the rubber plug's peg into its small seat with epoxy, and press the plug in until it is flush.
10. **Do not use thread-locking liquid or solvents.** Many of them crack polycarbonate.

## Fitting the collar

Do all of this before a pet wears it, and stay with the pet the first few times.

1. **Test the buckle.** Close the collar and pull it apart with a luggage scale. It has to open at no more than half of the pet's weight: 5 kg on the scale for a 10 kg dog. This limit is our own, not a standard. Try it ten times. If it holds longer, get another buckle.
2. **Weigh the whole collar.** Not over 2% of the pet's weight.
3. Fit it so that two fingers go under it flat. Tighter hurts the skin, and looser lets the unit slide round.
4. The unit belongs on top of the neck. **Its weight can pull it round to the throat.** There the satellite antenna faces the ground and finds little. If it does not stay up, this design does not suit that pet.
5. Start with an hour. **Look at the skin under it every day,** and take the collar off at night. Stop at any redness, rubbing or lost hair, or if the pet scratches at it.
6. **Never clip a lead to this collar.** It is made to come open. Use a harness or a second collar for walks.

Once a week, look for cracks, loose screws and a loose rubber plug. Change a cracked case at once.

## Using it

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The collar has its own card there, where you can name it.
2. Put the collar outside under open sky for five minutes. The first position can take a minute or two.
3. Paste the latitude and longitude into any map.

| What you see | What it means |
|---|---|
| A position with age 0 | The pet has hardly moved since that position |
| A growing age | It moved, but no new position was found, usually because it is under a roof |
| No position at all | It has not seen the sky since it was switched on or charged empty |
| The collar is shown as silent | Nothing was heard for about half an hour: out of range, battery empty or broken |

If the buckle opens, the collar lies where it fell and keeps reporting that place.

**If a pet is missing,** set `period_s` to 60 on the receiver's web page. The collar takes it after its next report, and only if it is in range. The battery then lasts about 2 days. Set it back afterwards.

**To charge it:**

1. **Take the collar off the pet, every time.** A charging battery and a cable do not belong on an animal.
2. Dry it. Do not charge it if water got inside, or if the case is cracked or bitten.
3. Open the rubber plug and connect a USB-C cable. It takes about 6 hours, on a surface that cannot burn, at room temperature and while somebody is at home.
4. Press the plug back in until it is flush.

### What it reports

| Name | Meaning |
|---|---|
| `latitude`, `longitude` | the last position found, in degrees |
| `position_age` | minutes for which that position may have been out of date |
| `motion` | yes if the pet moved since the last report |
| `sensor_fault` | sent only when the accelerometer or the satellite receiver does not answer |
| `battery_mv`, `charging`, `battery_low` | its battery |

### Settings

They can be changed on the receiver's web page, from a LoRaWAN gateway and over USB. A change takes effect after the collar's next report.

| Name | At first | Meaning |
|---|---|---|
| `period_s` | 600 | Seconds between reports. 60 to follow a missing pet |
| `sensitivity` | 6 | 1 to 10, where 10 feels the gentlest movements |

For USB, open the Arduino IDE's Serial Monitor with line ending "New Line" and type `help`. Close it and the collar starts again with the new settings.

## How it decides

- **Is it worth looking?** The accelerometer feels movement all the time, and the program checks it once a second. Before each report, the satellite receiver is switched on only if there was movement in at least 5 of those seconds since the last try. If the last position is out of date and the pet lies still, it tries again after an hour.
- **When does it give up?** After 20 seconds if fewer than 3 satellites are heard well, and after 60 seconds in any case. It gives itself twice as long if it has found no position for 2 hours.
- **Which position counts?** The fourth good one in a row, where the satellites stand well apart (HDOP up to 2.5). When time runs out, the best one with HDOP up to 6 is taken.

`nmea.h` and `satellites.h` know nothing about pets and can be copied unchanged into any other product with this module.

## Battery life

Expect to charge it **every 2 to 3 weeks**. That is an estimate for a new 500 mAh cell at the home receiver, with a report every 10 minutes. It has not been measured.

| Per day | Quiet pet, about mAh | Active pet, about mAh |
|---|---|---|
| Satellite receiver resting, 0.36 mA (data sheet) | 8.6 | 8.6 |
| Finding positions, 41 mA for about 13 s each (24 or 48 a day) | 3.6 | 7.2 |
| Tries under a roof | 0 | 1.4 |
| Processor asleep and accelerometer on | 1.5 | 1.5 |
| 144 reports | 1.2 | 1.2 |
| The cell's own loss | 0.5 | 0.5 |
| **Together** | **15.4** | **20.4** |
| **Lasts, with 400 mAh usable** | **26 days** | **20 days** |

A pet that is awake and outside all day may need a charge after two weeks. Charging it every second Sunday is an easy rule. More than half goes to the resting satellite module: see [what to improve](#to-make-this-a-product). The receiver warns when the battery is low. The collar then reports only once an hour, so do not wait.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there.

1. Connect the collar by USB and type `show` to see its DevEUI. Register it as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. Make the network server or Boodskap alert you when nothing was heard for half an hour.

To change settings, send a downlink on port 1. The collar takes it after its next report.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"period_minutes": 10}` | `00 01 B0 09` | Minutes between reports, 1 to 720 |
| `{"period_minutes": 1}` | `00 01 78` | Follow a missing pet |
| `{"sensitivity": 8}` | `00 29 10` | Feel gentler movements |
| `{"link": "receiver"}` | `02` | Go back to the home receiver |

The collar keeps within 30 seconds of sending a day, which is The Things Network's fair use limit. Far from the gateway each message takes longer, so **reports come less often than you set.** One a minute is then not possible.

## Limits and cautions

- **Not a safety device.** It cannot stop a pet from getting lost, and it may not find it. It is no replacement for a fence, a name tag and a microchip.
- **Only for pets.** Do not hide it on a person or in somebody's bag or car.
- **Bites.** In simulation the case holds 300 N (about 30 kg) on a 5 mm spot, with a margin of 2 or more for a good print. [Measured dog bites](https://pubmed.ncbi.nlm.nih.gov/9693626/) went up to 1,394 N, and 23% were over 400 N. **A dog that means to chew it can break it.** A badly printed case can break at once, even below 300 N. Biting again and again was not simulated.
- **If it is bitten open:** take it off the pet and put it outside, away from anything that burns. A pierced lithium cell can catch fire even hours later. If a piece of it was swallowed, call a vet at once.
- **Do not leave the pet alone with it** if the pet chews things, and take it off in a crate and with rough playmates.
- **Water.** The seal is meant for rain and splashes and has not been tested. It is not for swimming or baths. If water got in, unplug the battery and do not charge it.
- **Heat.** Do not leave it in a parked car or in strong sun off the pet. The cell should stay below 45 °C while it charges and 60 °C at any time.
- **Swollen battery.** If the case bulges or the seal opens, stop using it, and take the cell to a battery collection point.
- **Privacy.** Reports to the home receiver are signed, so they cannot be forged without your key, but they are **not encrypted**. Anyone in range with a similar radio can read where the pet is, and so where you live and when you walk. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

**What was simulated,** on the 3D model with the plastic at 40 to 60 °C. None of it is a physical test:

| Load | Margin, good print |
|---|---|
| Bite from above, 300 N on a 5 mm spot | 2.7 |
| Bite from the side, 300 N on a 5 mm spot | 2.0 |
| Caught on a branch, 150 N on the strap | 2.4 |
| Pulled sideways, 150 N | 10 |
| Lying on it, 200 N for 1,000 hours | 9.5 |

For a print whose layers stick badly, the side bite comes out at 0.7 and the branch at 0.9, which means that it breaks. Drops, the screws, the seal and the buckle were not simulated.

## Packaging

![The open box from above, with the pet finder collar and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 175 x 150 x 85 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

**Untested so far:** the print, the wiring, the radio range on an animal, how well it finds satellites on a neck, water, real bites, comfort, the buckle and the battery life.

- **Make it lighter.** One circuit board with its own certified radio module, the satellite chip and the charger, in place of today's three bought boards, could halve the size and open it to smaller dogs and cats.
- **Cut the satellite module's power** with a small transistor, and keep only its memory alive. That could nearly double the battery life.
- **Encrypt the home link** and give each unit its own secret key.
- **Add a way to reach further,** such as LTE-M or NB-IoT, for pets that leave the radio's range.
- **A home zone** with a warning when the pet leaves it, and a map in the app.
- **A light and a sound** to find the pet at night in the last metres.
- **Injection-moulded case** in a tough PC blend with the cell in its own sealed, puncture-resistant shell, welded or glued, and charging contacts without an opening.
- **A curved underside** with a soft pad, and a shape that stays on top of the neck.
- **Trials with vets** and an animal ethics review, for weight, skin, fit and the buckle's release force.
- **Standards to look at:** IEC 62133-2 for the cell, IEC 60529 for water (IP67 or better), and IEC 62368-1 for the electronics. We know of no binding standard for a pet collar's release force.
- **Approvals to look at in India:** WPC equipment type approval for the radio, and BIS certification for the lithium cell (IS 16046). Transport tests for lithium cells (UN 38.3) apply too. Other countries have their own, such as CE and FCC. Check the current rules with a test laboratory.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/pet_finder`](firmware/pet_finder) | The program. `pet_finder.ino` and `collar_watch.h` are about pets, `satellites.h` and `nmea.h` read the L76K. `wake_up.h`, `vibration.h` and `shake_math.h` come from the [shake sensor](https://github.com/boodskap/shake-sensor). `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the parametric source, the strength tests and the circuit board (`pcb`) |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.
