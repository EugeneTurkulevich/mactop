package app

import "testing"

func TestAdapterWorthShowing(t *testing.T) {
	tests := []struct {
		name         string
		adapter      AdapterPower
		batteryWatts float64
		want         bool
	}{
		{"no adapter", AdapterPower{InWatts: 0, LoadWatts: 12}, -12, false},
		{"full battery, adapter feeds the system", AdapterPower{Connected: true, InWatts: 11.67, LoadWatts: 11.67}, 0, false},
		{"readings a moment apart", AdapterPower{Connected: true, InWatts: 11.9, LoadWatts: 11.6}, 0, false},
		{"charging", AdapterPower{Connected: true, InWatts: 96, LoadWatts: 55}, 38, true},
		{"adapter too small for the load", AdapterPower{Connected: true, InWatts: 30, LoadWatts: 70}, -40, true},
		{"battery moves, telemetry agrees", AdapterPower{Connected: true, InWatts: 20, LoadWatts: 20}, 5, true},
		{"connected, no telemetry", AdapterPower{Connected: true}, 3, false},
	}
	for _, tt := range tests {
		if got := adapterWorthShowing(tt.adapter, tt.batteryWatts); got != tt.want {
			t.Errorf("%s: got %v, want %v", tt.name, got, tt.want)
		}
	}
}
