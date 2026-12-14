# NNRRWrt 内核驱动源（`nnrrwrt-drivers`）

[English](README.md) | 简体中文

[NNRRWrt](https://github.com/grislux55/nnrrwrt) 的树外 Linux 内核驱动源，提供面向最新 Linux 主线内核的 Airoha AN7581/AN7583 xPON MAC 控制器与光前端驱动。

## 模块与硬件支持

| 软件包 | 说明 |
| --- | --- |
| `kmod-airoha-xpon` | Airoha AN7581/AN7583 xPON MAC 控制器驱动 |
| `kmod-airoha-pon-frontend` | 光前端公共抽象核心 |
| `kmod-airoha-en7572` | Airoha EN7572 光前端驱动与配套固件 |
| `kmod-airoha-paged-bosa` | Semtech GN28L95 与 MaxLinear UX3363 分页 I2C BOSA 驱动 |

面向受支持的 Airoha AN7581/AN7583 光前端，覆盖 XG(S)-PON 与 10G-EPON 接入方向。

## Feed 接入

```text
src-git nnrrwrt_drivers https://github.com/grislux55/nnrrwrt-drivers.git
```

## 许可与致谢

本仓库采用 `GPL-2.0-only` 许可，基于上游 [pbs05/openwrt-pon-drivers](https://github.com/pbs05/openwrt-pon-drivers) 维护。
