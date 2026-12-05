// clpc_keys.h - report IDs of the AppleCLPC CPU energy counter.
// No CoreFoundation here, so clpc_keys_test.go can exercise it directly.
//
// macOS 27 stops refreshing the IOReport "Energy Model" CPU counters for
// readers without a private entitlement. The AppleCLPC driver still serves
// its own cumulative energy reports to any reader, but it does not list them
// among its channels: they have to be asked for by ID. The ID of a report is
// (table index << 32) | key, where the key is specific to the driver of each
// chip family and the index to the OS release.
//
// The indices and keys below are those of macmon v0.12.2
// (https://github.com/vladkens/macmon, MIT, Copyright (c) vladkens), which
// extracts them from Apple's kernelcaches; see its docs/clpc-discovery.md.
// They cover macOS 27.0 - 27.2.1. An unknown driver or another major release
// yields 0 and the callers fall back to the sources used before.
#ifndef CLPC_KEYS_H
#define CLPC_KEYS_H

#include <stdint.h>
#include <string.h>

#define CLPC_OS_MAJOR 27
#define CLPC_CPU_ENERGY_INDEX 16
// Group and channel name the report is subscribed under.
#define CLPC_GROUP "CLPC"
#define CLPC_CPU_ENERGY_NAME "CPU Energy"

typedef struct {
  const char *bundle;
  uint32_t cpu;
} ClpcDriverKeys;

// One aggregate CPU counter per driver, covering both dies on Ultra.
static const ClpcDriverKeys kClpcDriverKeys[] = {
    {"com.apple.driver.AppleT6000CLPCv3", 0x47479059},
    {"com.apple.driver.AppleT6002CLPC", 0xb501816b}, // M1 Ultra
    {"com.apple.driver.AppleT6020CLPC", 0xe301cd75},
    {"com.apple.driver.AppleT6022CLPC", 0x76f5fd21},
    {"com.apple.driver.AppleT6030CLPC", 0xbe03a01a},
    {"com.apple.driver.AppleT6031CLPC", 0xd81e0084},
    {"com.apple.driver.AppleT6032CLPC", 0xf4a21308},
    {"com.apple.driver.AppleT6041CLPC", 0x263cf1f0},
    {"com.apple.driver.AppleT6050CLPC", 0xd3ab60bb}, // M5 Max
    {"com.apple.driver.AppleT6050dCLPC", 0x18b3010e},
    {"com.apple.driver.AppleT8103CLPCv3", 0x2cdd31f2},
    {"com.apple.driver.AppleT8112CLPC", 0xb5435137}, // M2
    {"com.apple.driver.AppleT8122CLPC", 0x54b51c99},
    {"com.apple.driver.AppleT8132CLPC", 0x4a854d94},
    {"com.apple.driver.AppleT8140CLPC", 0x9bf54436},
    {"com.apple.driver.AppleT8142CLPC", 0x43708744}, // M5
    {"com.apple.driver.AppleT8152CLPC", 0x485d4bfc}, // M6
};

// Report ID of the CPU energy counter (nJ) of the driver with this bundle
// identifier on this macOS major release; 0 when it is not known.
static inline uint64_t clpcCpuEnergyReportID(const char *bundle, int osMajor) {
  if (bundle == NULL || osMajor != CLPC_OS_MAJOR)
    return 0;
  for (size_t i = 0; i < sizeof(kClpcDriverKeys) / sizeof(kClpcDriverKeys[0]);
       i++) {
    if (strcmp(kClpcDriverKeys[i].bundle, bundle) == 0)
      return ((uint64_t)CLPC_CPU_ENERGY_INDEX << 32) | kClpcDriverKeys[i].cpu;
  }
  return 0;
}

#endif
