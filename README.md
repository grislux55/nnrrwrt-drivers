# NNRRWrt Kernel Drivers (`nnrrwrt-drivers`)

English | [简体中文](README_zh.md)

Out-of-tree Linux kernel driver feed for [NNRRWrt](https://github.com/grislux55/nnrrwrt), providing Airoha AN7581/AN7583 xPON MAC and optical frontend drivers tracking the latest upstream Linux kernel.

## Modules & Hardware

| Package | Description |
| --- | --- |
| `kmod-airoha-xpon` | Airoha AN7581/AN7583 xPON MAC controller driver |
| `kmod-airoha-pon-frontend` | Common optical frontend abstraction layer |
| `kmod-airoha-en7572` | Airoha EN7572 optical frontend driver and firmware |
| `kmod-airoha-paged-bosa` | Paged I2C BOSA driver for Semtech GN28L95 and MaxLinear UX3363 |

Targets XG(S)-PON and 10G-EPON operation on supported Airoha AN7581/AN7583 optical frontends.

## Feed Integration

```text
src-git nnrrwrt_drivers https://github.com/grislux55/nnrrwrt-drivers.git
```

## License & Credits

Licensed under `GPL-2.0-only`. Built on upstream drivers from [pbs05/openwrt-pon-drivers](https://github.com/pbs05/openwrt-pon-drivers).
