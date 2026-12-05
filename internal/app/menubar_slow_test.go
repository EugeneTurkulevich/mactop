package app

import "testing"

func TestMenubarNetLink(t *testing.T) {
	wifi := &WiFiLinkInfo{InterfaceName: "en0", WiFiGeneration: "Wi-Fi 6", TxRateMbps: 1200, IsConnected: true}
	tests := []struct {
		name     string
		ethernet []EthernetLinkInfo
		wifi     *WiFiLinkInfo
		kind     int
		text     string
	}{
		{"nothing", nil, nil, 0, ""},
		{"wifi only", nil, wifi, 2, "Wi-Fi 6 · 1200 Mbps"},
		// The Wi-Fi interface is in the Ethernet list too; it is not a wire.
		{"wifi listed as ethernet", []EthernetLinkInfo{{Name: "en0", LinkUp: true, LinkSpeedMbps: 1200}}, wifi, 2, "Wi-Fi 6 · 1200 Mbps"},
		{"wire wins", []EthernetLinkInfo{{Name: "en7", LinkUp: true, LinkSpeedMbps: 1000}}, wifi, 1, FormatLinkSpeed(1000) + " · en7"},
		{"wire down", []EthernetLinkInfo{{Name: "en7", LinkSpeedMbps: 1000}}, wifi, 2, "Wi-Fi 6 · 1200 Mbps"},
		{"wifi off", nil, &WiFiLinkInfo{InterfaceName: "en0"}, 0, ""},
		{"generation unknown", nil, &WiFiLinkInfo{PHYMode: "802.11ax", TxRateMbps: 600, IsConnected: true}, 2, "802.11ax · 600 Mbps"},
	}
	for _, tt := range tests {
		kind, text := menubarNetLink(tt.ethernet, tt.wifi)
		if kind != tt.kind || text != tt.text {
			t.Errorf("%s: got %d %q, want %d %q", tt.name, kind, text, tt.kind, tt.text)
		}
	}
}
