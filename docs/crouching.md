[Español](agacharse.md) | [Back](../README.md#english)

# How Shay crouches

<p align="center"><img src="one-button-en.gif" alt="One button: crouch, whistle and stand up" width="860"></p>

Rogue has no crouch button. Shay only crouches when he goes into a bush, and stands up when he leaves. So the posture, the steps and the way guards see him were already in the game: what was missing was a way to ask for them.

## 1. Asking for the posture

When he goes into a bush, the game calls a function of Shay's body that adds one to a counter. When he leaves, another one takes one away. While the counter is not zero, he walks crouched. The mod uses those same two functions.

| Function | What it does |
| --- | --- |
| `body + 0x5d0` | Asks for the posture: adds one. With the second value at 1, he is hidden as well |
| `body + 0x5d8` | Gives it back: takes one away |
| `body + 0x600` | Says whether anybody is asking for it |

- It is a counter, so a real bush and the button do not get in each other's way.
- The mod reads the three pieces of code before using them. If they are not the ones it knows, it touches nothing and writes it in the log.
- He stands up by himself in scenes, at the helm and when another save loads.

## 2. Not invisible

The request of the mod has the second value at 0: crouched, but not hidden. Guards still see him, from nearer. The game already keeps how well a crouched person is seen in five numbers, and the mod lowers them while the posture lasts. When he stands up they go back to their exact value.

## 3. A button that already had an owner

Circle (or B) also loots bodies and opens chests. So the button is shared by time:

| What you do | What happens |
| --- | --- |
| Tap, standing | He crouches. The game does not see the button |
| Hold, standing | It is for the game: loot, open |
| Tap, crouched and walking | He stands up at once |
| Tap, crouched and still | He whistles |
| Hold, crouched and still | He stands up |
| On a wall or in the water | Everything is for the game |
| In a fight | The game gets it with no delay; holding it for half a second crouches |

Some controllers reach the game two ways at once. One press counts as one change: in the test, 200 taps of 40 to 270 ms crouched him 200 times.

## 4. The whistle

The game only lets somebody whistle when he is hidden. On the tap, the mod asks for the posture a second time, now with the hidden value, and passes the button to the game. It gives it back after 0.9 seconds.

<p align="center"><img src="whistle-en.jpg" alt="The waves of the whistle on the deck of a ship" width="860"></p>

**Seen in the game:** on 29 December 2026, on the deck of a ship and on a roof, the golden waves of the whistle came out, and the log shows the request and its return each time. During that 0.9 seconds guards take him as hidden. `Whistle = 0` turns it off, and `Whistle = 2` passes the button on without hiding him, which has not been tried yet.

Near an edge the game offers "Drop" on the same button. A tap crouches him there too: hold it to drop.

## 5. Running crouched

The animation goes at 1.4 m/s even when it is sped up. In each picture, the mod measures what Shay has just walked by himself and moves him a little further that way, up to 2.5 m/s. That is what was measured in the game.

- Against a wall he does not walk, so there is nothing to add.
- Before each push it checks that there is ground ahead and no wall.
- On the deck of a ship he is not pushed.

## 6. The hood and the neckerchief

They go up together when he crouches. They are the ones of the game: the neckerchief is Shay's mask against gas.

In revision 27, the hood came down as soon as he stopped running. If you aimed right then, his hands went to the hood in the middle of the shot. Now:

- While he aims, and a second and a half after, it does not move.
- It takes several seconds to come down, and never does it right after going up.
- The neckerchief stays as long as the hood does.

## 7. The name next to the button

It shows beside the button of the game, in the language of the game, and only while the game draws its own minimap. It does not appear in menus, the map, shops, scenes or loading screens. Nor when it is not needed: only with soldiers near, or for a few seconds when you crouch.

The code is in [`plugins/gen/sigilo.h`](../plugins/gen/sigilo.h), and its tests in [`plugins/sigilo_prueba.c`](../plugins/sigilo_prueba.c).

## The same button, with a weapon in his hand

Hold Circle (B on Xbox) to put the weapon away. Then hold it again to open chests, search bodies, use doors, take the helm or start missions. A line under the buttons of the game says so while he has the weapon out and there is no fight.
