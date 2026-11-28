# LabBreach-NFC

LabBreach-NFC is a little NFC game I made for the M5Stack Cardputer ADV.

You're in a lab where red virus goo is slowly taking over the walls. You have 60 seconds to make a cure by scanning ingredient cards before the goo takes over.

## Features

- 5 ingredients: Aloe, Honey, Lemon, Salt, and Wax
- Use your own RFID cards
- Random ingredient order and scan requirements
- 60-second countdown
- Animated virus goo with drips and bubbles
- Sound effects and countdown beeps
- Win and lose screens
- Saves your best completion time

## How to Play

1. Scan 5 RFID cards to set up your ingredients.
2. Tap any card to start the game.
3. Follow the prompts to scan the correct ingredients.
4. Each ingredient needs a random number of scans.
5. Finish all 5 ingredients before the timer runs out!

Correct scans push the goo back by 1 second. Wrong scans make it jump forward by 10 seconds.

## Hardware

- M5Stack Cardputer ADV
- M5Stack NFC Unit (ST25R3916)
- 5 RFID cards
- Optional: LEGO pieces to hold the NFC module

The NFC Unit connects to the Cardputer through the Grove port.

## Demo

[Watch the game in action on YouTube](https://youtu.be/55UnBIsQV9c)

## Installation

Download the latest firmware from the [Releases](../../releases) page.

1. Download the merged `.bin` firmware file.
2. Connect your Cardputer ADV to your computer with USB-C.
3. Open [ESP Web Tools](https://esptool.spacehu hn.com/).
4. Click Connect and select your Cardputer's serial port.
5. Choose the downloaded firmware file and set its flash address to `0x0`.
6. Click Program and wait for it to finish.
7. Restart your Cardputer and play!

## Source Code

The project was made in Arduino IDE using C++.

The game uses a canvas sprite for smooth animations, `millis()` for the timer, and Preferences to save your best time.

Made by me as a project to experiment with NFC and game development. Meta Muse helped me with coding, and ChatGPT helped revise this README.
