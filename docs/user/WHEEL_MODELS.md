# Which wheel does the game see?

GT7 and GT Sport only know certain wheels. RyGT therefore tells the game that you have one of those, whatever wheel you own. You find the choice in the launcher under **Wheel & Pedals > Wheel > Game sees**. It decides:

- the wheel's name and button page in the game,
- the kind of force feedback the game sends,
- whether the game sends its own vibration.

The launcher sets it when you pick your wheel at **My wheel is**. A change counts from the next start of the game.

> **Experimental.** The automatic choice is our closest match, not a rule. Force feedback is personal: try a few and keep the one that feels best in your hands.

## What you can choose

| Game sees | GT7 1.73 | GT7 1.71 | GT Sport |
|---|---|---|---|
| Fanatec Podium | yes | yes | yes |
| Fanatec GT DD Pro, GT DD Extreme, CSL Elite | yes | yes | no |
| Logitech G29 / G923 | yes | yes | yes |
| Logitech G PRO, RS50 | yes | yes | no |
| Thrustmaster T300RS | yes | yes | yes |
| Thrustmaster T-GT, T598, T150 | yes | yes | no |
| MOZA R5 / R16 | yes | no | no |

Every choice works with any wheel that has force feedback in Windows. You don't need to own the wheel you pick.

## What the launcher picks for you in GT7

| Your wheel | Game sees |
|---|---|
| Fanatec DD1, DD2 | Fanatec Podium |
| Fanatec GT DD Pro, CSL DD, ClubSport DD | Fanatec GT DD Pro |
| Fanatec CSL Elite, ClubSport V2 and V2.5, CSR Elite | Fanatec CSL Elite |
| Any other Fanatec | Fanatec Podium |
| Logitech G PRO | Logitech G PRO |
| Logitech G29, G923, RS50 and any other Logitech | Logitech G29 / G923 |
| Thrustmaster T300RS, T-GT, T598, T150, T248, TX, TS-XW, T818 and any other Thrustmaster | Thrustmaster T300RS |
| MOZA R3, R5, R9, R12, R16 and any other MOZA | MOZA R5 / R16 in 1.73, Fanatec Podium in 1.71 |
| Simagic, Simucube, Asetek and every other make | Fanatec Podium |

- Many bases look the same to a PC. A GT DD Extreme, for example, can be taken for a GT DD Pro. If that happens, choose the right base yourself at **Game sees**.
- The name depends on the base. Changing the rim changes nothing here.
- The Fanatec Podium has a second pair of paddles, L4 and R4: the left and right indicator, unless you change it in GT7. Click them on the launcher's drawing to map them to any two buttons of your wheel.
- After an update from 1.71 to 1.73, pick your MOZA again at **My wheel is** to get the MOZA choice.
- GT Sport: a Logitech is a G29, a T300RS is itself and every other wheel is a Fanatec Podium.

## Another wheel, other button jobs

> **Check your buttons before you race.** GT7 keeps a separate button page for each wheel. After a change at **Game sees**, the same button can do something else.

Two things decide what a button does:

1. **The launcher** decides which PlayStation button it is, such as Triangle or L2. This stays the same when you choose another wheel.
2. **GT7** decides what that button does, such as the lights or the wipers. This is different for each wheel.

In our own game, for example, Triangle flashes the high beams as a Fanatec Podium, but is reverse as a Thrustmaster T300RS. Changes you made on one wheel's page don't come along to the next.

**The launcher shows both.** Click a button on the drawing: "Mapped to" is the button of your wheel, "In GT7" is what it does in the game with the wheel you chose at **Game sees**. Or just hold the mouse on a button, or press it on your wheel: a tip shows its job in GT7. The launcher reads this from GT7's save and never changes it. A few wheels say "See its page in GT7" until you change a button there once.

To change what a button does, open the button page in GT7. GT7 remembers it for that wheel, and the launcher shows it once the game has saved.

## How they differ in feel

| Game sees | Force | The game's vibration |
|---|---|---|
| Fanatec Podium, CSL Elite | fine, smoothed by RyGT | none |
| Fanatec GT DD Pro, GT DD Extreme | the same as a Podium | yes, starts at 20% |
| MOZA R5 / R16 | fine, smoothed by RyGT; the game leaves out some effects it sends to other wheels | yes, starts at 200% |
| Logitech (all) | coarser steps | not played |
| Thrustmaster (all) | coarser steps | none |

**Does a Logitech or a Thrustmaster feel coarse, above all with a direct drive base? Try Fanatec Podium.** The game then shows a Fanatec's name and buttons, and you get its finest force.

## Is the force too weak? Check the game first

GT7 has two force settings of its own, in **Controller Settings** under **Steering Force Feedback**. They count whatever you choose at "Game sees".

![GT7's Steering Force Feedback settings: Max. Torque and Sensitivity, both at 10, with the game's warning about strong shocks and vibrations](images/gt7-force-feedback.png)

*The two settings in GT7, here at their highest.*

What the game says about them, in short:

| GT7 setting | What it changes | Higher | Lower |
|---|---|---|---|
| **Force Feedback Max. Torque** | the strongest force the wheel may give | you feel less from the tyres in hard corners | the car feels more responsive |
| **Force Feedback Sensitivity** | the resistance when you begin to turn the wheel | the wheel reacts more to every change | the steering is calmer on the straights |

There is no single right value: GT7 leaves both to your driving style.

**Our recommendation for a direct drive base:** work up to Max. Torque 7 or 8 and Sensitivity 10. That keeps most of the strength and more of the tyre feel in hard corners. Go to 10 on both only if you want everything the base can give.

**What we found:** with both at about half, the force was much weaker than the base can give. On a 9 Nm Simagic, the full force only came with both at 10. So set these two first, then use **Strength** in the launcher and your wheel's own software for the rest. Keep them the same when you compare two choices at "Game sees".

> **Careful with a high Max. Torque.** GT7 warns that, depending on the car and your settings, it can cause strong shocks and vibrations. Raise it a step at a time, keep both hands on the wheel, and if it ever feels unsafe, turn it down before you drive on.

The names and buttons of the G PRO, RS50, T-GT, T598, T150 and GT DD Extreme are new in RyGT. If one of them doesn't work with your wheel, go back to the choice you had and tell us.

**For those who edit files by hand:** the launcher saves "Game sees" as `Present` in the game's `ryty-wheel.ini`. All settings in that file are explained in [Input mapping](INPUT_MAPPING.md#ryty-wheelini).
