package app

// No sensor reports what the built-in display draws beyond its backlight
// (SMC "PDBR" is the backlight alone), and no rail follows the display
// only: the candidates (P3F2, PPSC, PPMC) move with the chip's load too.
// What is left is the system total. On an M5 Max MacBook Pro on battery,
// putting the display to sleep and waking it, four times 16 s each way,
// the total fell by more than the backlight, the keyboard's backlight, the
// chip and the memory together explain:
//
//	1.49 W  desktop, 120 Hz, low power mode, backlight 2.0 W
//	1.61 W  desktop,  60 Hz, low power mode, backlight 2.2 W
//	1.66 W  desktop, 120 Hz,                 backlight 0.8 W
//	1.79 W  full-screen video, 120 Hz,       backlight 4.2 W
//
// Single cycles ran from 1.2 W to 2.0 W. So it does not follow the
// brightness or the refresh rate, and moving pictures add at most a few
// tenths, which these runs cannot tell from conversion losses of a stronger
// backlight.
const displayOtherWatts = 1.6

// estimateDisplayOtherPower returns what the built-in display draws beyond
// its backlight while it is lit, in watts. It is everything that goes away
// with the display and has no reading of its own: the panel's electronics
// for the most part, but not provably them alone. Good to about 0.2 W, on
// the one machine it was measured on.
func estimateDisplayOtherPower(displayOn bool) float64 {
	if !displayOn {
		return 0
	}
	return displayOtherWatts
}
