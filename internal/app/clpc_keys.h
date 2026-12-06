// clpc_keys.h - report IDs of the AppleCLPC CPU, ANE and whole-chip energy
// counters.
// No CoreFoundation here, so clpc_keys_test.go can exercise it directly.
//
// macOS 27 stops refreshing the IOReport "Energy Model" CPU and ANE counters
// for readers without a private entitlement. The AppleCLPC driver still serves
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
#define CLPC_ANE_ENERGY_INDEX 24
#define CLPC_CHIP_ENERGY_INDEX 9
// Group and channel names the reports are subscribed under.
#define CLPC_GROUP "CLPC"
#define CLPC_CPU_ENERGY_NAME "CPU Energy"
#define CLPC_ANE_ENERGY_NAME "ANE"
#define CLPC_CHIP_ENERGY_NAME "Package Energy"

typedef enum {
  CLPC_COUNTER_CPU = 0,
  CLPC_COUNTER_ANE = 1,
  // The whole chip: the blocks above and those with no counter of their own.
  CLPC_COUNTER_CHIP = 2
} ClpcCounter;

typedef struct {
  const char *bundle;
  uint32_t cpu;
  uint32_t ane;
  uint32_t chip;
} ClpcDriverKeys;

// One aggregate counter of each kind per driver, covering both dies on Ultra.
static const ClpcDriverKeys kClpcDriverKeys[] = {
    {"com.apple.driver.AppleT6000CLPCv3", 0x47479059, 0x9aaa17f8, 0x3c7af4b5},
    {"com.apple.driver.AppleT6002CLPC", 0xb501816b, 0x14d5a574, 0xe16c1380}, // M1 Ultra
    {"com.apple.driver.AppleT6020CLPC", 0xe301cd75, 0x7415fb0f, 0x9877104c},
    {"com.apple.driver.AppleT6022CLPC", 0x76f5fd21, 0x3c097307, 0xef56ddf3},
    {"com.apple.driver.AppleT6030CLPC", 0xbe03a01a, 0xb8990c38, 0xd9ac8450},
    {"com.apple.driver.AppleT6031CLPC", 0xd81e0084, 0x313a3be1, 0xfc3fce99},
    {"com.apple.driver.AppleT6032CLPC", 0xf4a21308, 0x63dc8e25, 0xfaa8ecc3},
    {"com.apple.driver.AppleT6041CLPC", 0x263cf1f0, 0x7849fb5c, 0xf70848a3},
    {"com.apple.driver.AppleT6050CLPC", 0xd3ab60bb, 0x8c0f1c59, 0x958cfda5}, // M5 Max
    {"com.apple.driver.AppleT6050dCLPC", 0x18b3010e, 0x188bd883, 0x9ee79a95},
    {"com.apple.driver.AppleT8103CLPCv3", 0x2cdd31f2, 0x0667fb81, 0xd6858d06},
    {"com.apple.driver.AppleT8112CLPC", 0xb5435137, 0xea089c36, 0x824bcad4}, // M2
    {"com.apple.driver.AppleT8122CLPC", 0x54b51c99, 0x960afe2f, 0x9709cb31},
    {"com.apple.driver.AppleT8132CLPC", 0x4a854d94, 0x1ff4a9ec, 0x6ab990d0},
    {"com.apple.driver.AppleT8140CLPC", 0x9bf54436, 0x569d941b, 0x7f14616c},
    {"com.apple.driver.AppleT8142CLPC", 0x43708744, 0xbc5efdf0, 0xa65ab9a8}, // M5
    {"com.apple.driver.AppleT8152CLPC", 0x485d4bfc, 0x9380c6bb, 0xf6ed063b}, // M6
};

// Report ID of an energy counter (nJ) of the driver with this bundle
// identifier on this macOS major release; 0 when it is not known.
static inline uint64_t clpcEnergyReportID(const char *bundle, int osMajor,
                                          ClpcCounter counter) {
  if (bundle == NULL || osMajor != CLPC_OS_MAJOR)
    return 0;
  for (size_t i = 0; i < sizeof(kClpcDriverKeys) / sizeof(kClpcDriverKeys[0]);
       i++) {
    if (strcmp(kClpcDriverKeys[i].bundle, bundle) != 0)
      continue;
    if (counter == CLPC_COUNTER_ANE)
      return ((uint64_t)CLPC_ANE_ENERGY_INDEX << 32) | kClpcDriverKeys[i].ane;
    if (counter == CLPC_COUNTER_CHIP)
      return ((uint64_t)CLPC_CHIP_ENERGY_INDEX << 32) | kClpcDriverKeys[i].chip;
    return ((uint64_t)CLPC_CPU_ENERGY_INDEX << 32) | kClpcDriverKeys[i].cpu;
  }
  return 0;
}

#endif
