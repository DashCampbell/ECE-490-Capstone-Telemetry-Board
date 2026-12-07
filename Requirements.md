# Telemetry Board Requirements

## Overview:
* The telemetry board's primary purpose is to collect, store, and send telemetry data in real time.
	* Examples: Altitude, Temperature, Location, Orientation, etc.
* In addition to collecting data from the flight controller, the board will also have its own sensors, some sensors may be redundant.
* Wireless communication is needed for the board to send telemetry data in real time. 

## Board Requirements:
* Wireless communication using LoRa Peer to Peer (P2P)
* Data must be stored on a microSD card.
* Battery powered:
	* The battery has not been chosen, a rough guess would be a 9V to 20V battery.
* A voltage regulator to step battery voltage down to 3.3V
	* Some sensors might need 5V, in which case an additional voltage regulator will be needed for 5V power.
* A USB-C connection that can supply power, and provide serial communication between the board and a computer.
* Must be able to communicate with a flight controller.
	* From research, most flight controllers can communicate using the UART communication protocol. 
	* The currently selected flight controller: [https://epicfpv.ca/products/micoair743-lite-fc-only](https://epicfpv.ca/products/micoair743-lite-fc-only)
* ESD protection (fuse, TVS diodes, etc.)
* An LED indicating power is on.
* At least one LED controlled by the MCU.
	* Will be a blinking LED.
	* Used to confirm if the MCU is working.
* Telemtry sensors (subject to change):
	* A GNSS
		* Used to track location.
	* An altitude sensor (barometric meter)
	* A temperature and humidity sensor 
* An MCU to control the board.
* A serial wire debug (SWD) connection to flash firmware on the MCU.

## PCB Constaints:
* Must be able to fit inside the glider.
	* The board area must be less than 100mm x 100mm
* Comply with [JLCPCB capabilities](https://jlcpcb.com/capabilities/Capabilities) for a 4-layer (multi-layer) board.
* Base material is FR-4.
* PCB Thickness: 1.6mm
* Minimum component size: 0603
* Mounting Holes: 4 M3 holes (mounting hole diameter: 4mm)
* Use a 4-Layer PCB:
	* Inner layers are solid GND/Power planes.
	* Better for RF applications.
	* Lower EMI than 2-layer boards.
	* Easier to control impedance.
	* Reference: [2 Layer vs 4 Layer PCB: Differences, Cost, Lead Time and How to Choose](https://www.queenems.com/blog/2-layer-vs-4-layer-pcb/) 
* PCB Stackup (Top -> Bottom Layer):
	1. Signal
	2. GND
	3. GND or Power
	4. Signal  
* Layout:
	* All PCB components should be placed on the top layer.
	* Separate RF components from digital components.
* Routing:
	* Route traces on only the top or bottom layer.
	* Use orthogonal trace routing for low speed signals. See [Pros and Cons of Orthogonal Trace Routing in Multilayer PCBs](https://resources.altium.com/p/case-against-orthogonal-trace-routing-multilayer-pcbs)

## MCU Requirements:
* Use an STM32 microcontroller.
* One UART connection for the flight controller.
* At least one I2C connection to interface with sensors.
* At least one UART and I2C connection to interface with a GNSS.
* At least one SPI connection to interface with a LoRa transceiver.
* Some GPIO pins to interface with sensors.  
* One UART connection for USB-C. (Not needed if MCU supports USB 2.0)
* One SPI connection to interface with a microSD card.
* One GPIO pin to control an LED.
* Easy to solder (LQFP package type or similar)

### Estimated Minimum MCU Peripherals Needed:
* At least 2x SPI interfaces.
* At least 2x UART interfaces
* At least 2x I2C interfaces.
* At least 1x USB 2.0 interface
* Pin Count:
  * SPI: 2 * 4 = 8
  * UART: 2 * 2 = 4
  * I2C: 2 * 2 = 4
  * USB 2.0: 1 * 2 = 2
  * GPIOs (interrupts, resets, DIOs, etc.):
    * Temperature Sensor: 1
    * LoRa Module: 7
    * GNSS: 3
    * LED: 1
  * SWD:
    * SW Reset
    * SWDIO
    * SWCLK
    * SWIM
  * HSE Clock: 1
  * **Total Pins**: 35 
* Including power pins, the total required pin count will be over 40. Therefore, a minimum pin count of 48 is required, with a recommended pin count of 64.

## Main Board Components:
PCB parts are not finalized.
* One STM32 Microcontroller:
	* [~~STM32WL5x/Ex~~](https://www.st.com/en/microcontrollers-microprocessors/stm32wl5x-ex.html) 
		* Includes a built-in Lora Transceiver, but may not have enough peripherals. 
		* Max clock speed is low (48 MHz)
		* Low RAM (64 kb)
	* [~~STM32G4x1~~](https://www.st.com/en/microcontrollers-microprocessors/stm32g4x1.html)
		* Has a USB 2.0 full speed data interface, so no USB to UART Serial converter required. Does not include a Lora Transceiver.
		* [STM32G491RET6](https://www.digikey.ca/en/products/detail/stmicroelectronics/STM32G491RET6/13592591) (64-LQFP)
	* [STM32L4x2 series](https://www.digikey.ca/en/product-highlight/s/stmicroelectronics/stm32-l4)
      * Excel at low power consumption.
      * Also supports USB 2.0
      * Meets the minimum peripheral requirements.
      * [~~STM32L452CET6~~](https://www.digikey.com/en/products/detail/stmicroelectronics/STM32L452CET6/18085411) (48-LQFP)
      * [STM32L452RCT6](https://www.digikey.ca/en/products/detail/stmicroelectronics/STM32L452RCT6/7313366) (64-LQFP) (512kb Flash, 160kb SRAM) (**Best Option**)
* One external clock for the MCU.
* A 3.3V Voltage Regulator:
	* [AMS1117-3.3](https://mm.digikey.com/Volume0/opasdata/d220001/medias/docus/7158/5272_AMS1117-3.3.pdf)
* USB-C:
	* One USB-C connector.
	* One USB to UART serial converter (if MCU does not have a USB interface)
* LoRa:
	* One LoRa Transceiver (SX1261, RM126x, etc).
		* [~~DL-RFM69HC~~](https://www.digikey.ca/en/products/detail/sparkfun-electronics/13909/6023504) (RFM69HCW)
		  * [DL-RFM69HC Breakout Board](https://www.adafruit.com/product/3071)
		* [~~Semtech SX1231~~](https://www.digikey.com/en/products/detail/semtech-corporation/SX1231IMLTRT/2207517)
		* Final Pick: [RFM9x LoRa Packet](https://www.mouser.ca/en/ProductDetail/RF-Solutions/RFM95W-868S2?qs=OlC7AqGiEDnmrtVOomfBWA%3D%3D) ([datasheet](https://cdn.sparkfun.com/assets/a/e/7/e/b/RFM95_96_97_98W.pdf), [datasheet2](https://www.nicerf.com/pdf/lora127x-c1-100mw-lora-wireless-transceiver-module-v3.2.pdf))
		  * Gets better range than the RFM69HCW. Typically 2km in line of sight, can go up to 20km with directional antennas.
			* Already have a RFM9x dev board.
		  * [Amazon Link](https://www.amazon.ca/OLurkthu-RFM95W-Commercial-Transceiver-915MHz/dp/B0HJHTDPFM?crid=1DW055L5C9WHS&dib=eyJ2IjoiMSJ9.S9fCXGfeP20aNMM9dmbExaBDlm8R3kTg5zFcWQ_21O8FVitzCUU01FxQynZaO4kflijqPXPpieiRacuTD1lSwfTBYXPFW2j0qLiSmOgLsodeCCmi1vzNbxL7XnGGh_Rb6S03uh8HszdrD8YCVXntxjM_nBI6dxPin44SUgL0mu8YOeuA2xFG168CjGuLpC5PVSoPZm8BjpXlRQkc3rmcxalrcal72ge1O42WTFezaIk5sNpci6QuUvMR_iBD1WDn0ORAkKaV4lMnGKuhIR4Qdrl5oYYsy7eRPQcOotkZSzQ._bXsdyFQfofP-64T70nRXQDHBsjLY4xA7VoVrpmHTpU&dib_tag=se&keywords=LoRa+RFM95W&qid=1794500471&sprefix=lora+rfm95w%2Caps%2C181&sr=8-8)
	* One LoRa antenna (50 Ohm antenna).
		* RP-SMA JACK R/A 50 OHM PCB
* ~~One Pressure sensor (barometric meter)~~:
	* [MPL3115A2ST1](https://www.digikey.ca/en/products/detail/stmicroelectronics/MPL3115A2ST1/16538792)
* One Temperature/Humidity sensor:
	* [~~LM75BIMMX-3/NOPB~~](https://www.digikey.ca/en/products/detail/texas-instruments/LM75BIMMX-3-NOPB/1871951) (Only temperature)
	* [HDC2080DMBR](https://www.digikey.ca/en/products/detail/texas-instruments/HDC2080DMBR/9692560) (humidity and temperature sensor)
* GNSS:
	* One GNSS transceiver.
		* [MAX-M10M-20B](https://www.digikey.ca/en/products/detail/u-blox/MAX-M10M-20B/28314774) ([datasheet](https://content.u-blox.com/sites/default/files/documents/MAX-M10M-20B_IntegrationManual_UBXDOC-963802114-13064.pdf?utm_content=UBXDOC-963802114-13064))
	* One GNSS antenna (50 Ohm antenna).
* One 0805 LED for MCU
* One 0805 LED for battery power
* One 0805 LED for USB power
* One microSD Card Slot (SMD)
* One connector for Power and GND.
* 1 UART connector for the flight controller.
* ESD Protection:
	* At least one TVS diode.

## Reference Designs:

[1]: "STM32 PCB Design - Complete Walkthrough - Altium Designer & JLCPCB - Phil's Lab #41", Dec 5, 2021. [Online]. https://www.youtube.com/watch?v=PMEpQZ90f34

[2]: "KiCad 7 STM32 Bluetooth Hardware Design (1/2 Schematic) - Phil's Lab #127", Dec 15, 2023. [Online]. https://www.youtube.com/watch?v=PlXd3lLZ4vc
* Design tutorial for a 4-layer PCB with STM32, USB-C, and RF design.

[3]: "EcoCar Sally Prototype - RF Board", https://github.com/UAlberta-EcoCar/Sally-Electrical-Design/tree/RF-Board
* A PCB that uses LoRa and GNSS.
