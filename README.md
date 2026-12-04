## Bellringer USB kapcsoló irányító

### Leírás
Ez a projekt egy USB HID billentyűzetet valósít meg Adafruit TinyUSB segítségével.

A rendszer két GPIO bemenetet figyel, amelyek GND-re történő rövidre zárásával billentyűleütést lehet kiváltani.

### Működés
- **GP1:** A `3` billentyűt küldi.
- **GP2:** A `2` billentyűt küldi.
- A GPIO-t folyamatosan legalább **3 másodpercig** GND-re kell kötni.
- A kapcsolat megszakítása a 3 másodperces időzítőt visszaállítja.
- A billentyűleütés időtartama 100 ms.
- A bemenetek között 30 ms-os pergésmentesítés működik.
- Egy bemenet aktiválása után 3 másodperces cooldown következik.

### Hardver
A GPIO pineket GND-re kell rövidre zárni az aktiváláshoz. A bemenetek belső felhúzóellenállást használnak (`INPUT_PULLUP`).

---

## Bellringer USB switch conntroller

### Description
This project implements a USB HID keyboard using Adafruit TinyUSB.

It monitors two GPIO inputs. Bridging either GPIO to GND triggers a keyboard key press.

### Operation
- **GP1:** Sends the `3` key.
- **GP2:** Sends the `2` key.
- The GPIO must remain connected to GND for at least **3 seconds**.
- Disconnecting the GPIO resets the 3-second timer.
- Key press duration: 100 ms.
- Input debounce: 30 ms.
- Cooldown after activation: 3 seconds.

### Hardware
Connect the GPIO pins to GND to activate them. The inputs use internal pull-up resistors (`INPUT_PULLUP`).
