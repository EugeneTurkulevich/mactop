package app

import "testing"

func TestClpcCPUEnergyReportID(t *testing.T) {
	// Full IDs as macmon's static catalog lists them for macOS 27:
	// M1 Ultra, M2, M5, and the M5 Pro/Max driver checked on hardware.
	known := map[string]uint64{
		"com.apple.driver.AppleT6002CLPC": 0x00000010_b501816b,
		"com.apple.driver.AppleT8112CLPC": 0x00000010_b5435137,
		"com.apple.driver.AppleT8142CLPC": 0x00000010_43708744,
		"com.apple.driver.AppleT6050CLPC": 0x00000010_d3ab60bb,
	}
	for bundle, want := range known {
		if got := clpcCPUEnergyReportID(bundle, 27); got != want {
			t.Errorf("clpcCpuEnergyReportID(%q, 27) = %#x, want %#x", bundle, got, want)
		}
	}
}

func TestClpcCPUEnergyReportIDUnknown(t *testing.T) {
	// The table index moves between major releases, so an ID is only good
	// for the release it was extracted from.
	for _, major := range []int{0, 15, 26, 28, 127} {
		if got := clpcCPUEnergyReportID("com.apple.driver.AppleT8112CLPC", major); got != 0 {
			t.Errorf("macOS %d: got %#x, want 0", major, got)
		}
	}
	for _, bundle := range []string{"", "AppleT8112CLPC", "com.apple.driver.AppleUnknownCLPC", "com.apple.driver.AppleT6050CLPC "} {
		if got := clpcCPUEnergyReportID(bundle, 27); got != 0 {
			t.Errorf("bundle %q: got %#x, want 0", bundle, got)
		}
	}
}
