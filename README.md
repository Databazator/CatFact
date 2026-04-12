# Cat fact

Ever needed to print a fact at the press of a button? Cat Fact is a silly application that inputs strings of text into a currently focused window, be it an input field in a chat application or a game.

<p align="center">
<img src=imgs/screenshot.png alt="App screenshot" style="width:60%; height:auto;">
</p>

## Hotkeys

Hotkeys are what triggers the fact input. When the hotkey is pressed, the associated actions on the panel will be performed in sequence. For the so called "*in-game*" hotkeys, first the Chat is opened (***Enter*** by default, can be rebound by clicking on the little ***x*** and pressing a different key), then a *random fact* from the selected *Fact Set* is printed and then the message is send by another key input (***Enter*** by default).

## Facts

Nothing fancy, they are defined in text files for simplicity in the associated Facts folder. You can create your own sets or expand the sample ones. If the folder is not found, there are some hardcoded fallback facts that will be loaded instead.

## Usage in games

Some games block synthetic input for obvious reasons and so Cat Fact might not work in them.
Also it very well might be against the TOS. Use at your own discretion.

## Future features 

- Fully configurable hotkeys
- Persistent hotkey configuration
- wheee