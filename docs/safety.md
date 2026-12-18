# Safety requirements

Safety never depends on software outside the ESP32 or on any network connection.

1. **Auto-stop.** Cut power to both motors on a current spike or stall, tuned from real test data so normal air drag does not trigger it.
2. **Hardware e-stop.** A physical switch in the power line that works even if code hangs.
3. **Active braking**, not just power cut, so the rope does not coast through a hit.
4. **Breakaway coupling** between motor shaft and rope so a tangle pulls free instead of yanking a leg.
5. **Both motors stop together** on any trip, never one side alone.
6. **Posts weighted or bolted** so rope tension cannot tip them.
7. **First test of any change:** no rope attached, then low speed, then full speed.
8. **The AI layer may advise and coach but can never delay or override a stop.**

## Calibrating the current stop

The stop threshold is not known yet and must be measured on your build:

1. With no rope attached, run at low speed and log the current readings (`status` over Serial).
2. Attach the rope and run at jump speed with no one jumping. Note the highest normal reading.
3. Set `HIT_THRESHOLD_MA` in the firmware a safe margin above that, then test with a deliberate soft hit (for example, a foam pool noodle), never a body, until it stops every time.
