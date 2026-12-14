<div align="center">

<img src="runtime/ff.png" width="128" alt="FF-SlowSeparation icon">

# 🏁 FF-SlowSeparation

### Fast Fusion, running natively on Windows, Linux & Steam Deck

*A 100% Pure-Rust static recompilation of the Nintendo Switch 2 game, not an emulator.*

[![Platform](https://img.shields.io/badge/platform-Windows%2010%2F11%20%7C%20Linux%20%7C%20Steam%20Deck-0078D6?style=for-the-badge&logo=linux&logoColor=white)](#-requirements)
[![Vulkan](https://img.shields.io/badge/Vulkan-1.4%20%7C%201.3-AC162C?style=for-the-badge&logo=vulkan&logoColor=white)](#-under-the-hood)
[![Toolchain](https://img.shields.io/badge/pipeline-100%25%20Pure--Rust-DEA584?style=for-the-badge&logo=rust&logoColor=white)](#-under-the-hood)
[![Game version](https://img.shields.io/badge/game-1.4.0%20%7C%201.0.0-40E0FF?style=for-the-badge&labelColor=0B0A1F)](#-quick-start)
[![Release](https://img.shields.io/badge/release-0.3.0-FF2E88?style=for-the-badge&labelColor=0B0A1F)](https://github.com/STS78721/SlowSeparation/releases)
[![License](https://img.shields.io/badge/license-GPL--3.0%2B-blue?style=for-the-badge)](#-credits--licence)

**[Quick start](#-quick-start)** · **[Features](#-highlights)** · **[Status](#-status)** · **[How it works](#-under-the-hood)** · **[Changelog](CHANGELOG.md)** · **[Credits](#-credits--licence)**

</div>

---

> [!IMPORTANT]
> **No game files are included.** You need your own legally dumped copy of **Fast Fusion (`1.4.0` Pure Update or `1.0.0` launch release)** as a `.nup` container or extracted `exefs` + `romfs`. This repository contains only the recompiler, the runtime, the launcher, and the setup tools.

> [!NOTE]
> **Current release: `0.3.0`** — ships the **complete all-vendor Tier 1 Hybrid graphics, frame-generation & low-latency stack** driven directly by Fast Fusion's native NVN2 engine depth + motion vectors (**3.3–3.4× lower 4K GPU load** across **NVIDIA Streamline DLSS 4/4.5 + DLSS-G 2×–6× MFG + Reflex**, **AMD FSR 4.1.2 ML / 3.1.6 + Native Vulkan AMD FSR Frame Generation with HUD protection + Anti-Lag 2**, **Intel XeSS 2/3 + Intel XeSS-FG + Intel XeLL**, **Universal GPU Optical-Flow FG 2×–4×**, **FSR 1.0 / NIS / MAKO**, and **Experimental Pure-Vulkan Frame Warp** off by default), **OLED VRR flicker guards**, **native Linux & Steam Deck AppImage**, **direct in-place `.nup` RomFS (`TOTKRFS2`, zero duplication)**, **single-file `shader-cache.pack` (`TKSPACK1`)**, **tear-free `VK_PRESENT=fifo` default**, and **`#26` long-session render-target OOM recovery** on top of the 100% Pure-Rust `SteelTemple-RS` pipeline, dual `v1.4.0` + `v1.0.0` support, automatic Vulkan 1.4 fast-path, and universal SSE4.2 (`x86-64-v2`) runtime compatibility. Clean installs start on a safe, hardware-agnostic baseline (`1920x1080` windowed, Original 1:1 internal resolution, `fifo` V-Sync, FSR 1.0, FG/Latency/Frame Warp Off).

## ✨ Highlights

<table>
<tr>
<td width="50%" valign="top">

### 🦀 100% Pure-Rust Pipeline & SM86 Shader Compiler
Every ARM64 instruction of `main`, `subsdk0`, `subsdk1`, and `sdk` is lifted ahead of time by `st-recomp.exe` (**~0.6s**) and compiled natively into `ff.exe` (**~18s**). Switch 2 Ampere (`SM86`) shaders compile natively via Pure-Rust `st-sm86-spirv` (`ns2_xlate.exe`) with **zero Python** and **zero `.NET`** dependencies.

### ⚡ Automatic Vulkan 1.4 Fast-Path & 66× Faster Loads
Automatically activates **Vulkan 1.4** (`maintenance5`, `maintenance6`, `host_image_copy`, `uint8` indices) on supported drivers with transparent Vulkan 1.3 fallback (`NS2_VK14=0` toggle). Span-cached memory validation eliminates track-load freezes (Mercium load cut from **25.7s → 0.38s**) and in-race allocation spikes for a locked **60.0 FPS**.

### 🔭 Tier 1 Hybrid Upscaling, Frame Gen & Low Latency
Feeds Fast Fusion's native NVN2 engine depth and motion vectors directly into **NVIDIA DLSS 4/4.5 + DLSS-G (2×–6× MFG) + Reflex**, **AMD FSR 4.1.2 ML / 3.1.6 + Native Vulkan AMD FSR FG (with 3-layer HUD protection) + Anti-Lag 2**, and **Intel XeSS 2/3 + XeSS-FG + XeLL** (**3.3–3.4× lower 4K GPU load**, OLED VRR flicker guards), alongside **Universal Compute Optical-Flow FG (2×–4×)**, **AMD FSR 1.0 (default) / NVIDIA NIS / MAKO**, **Experimental Pure-Vulkan Frame Warp** (off by default), and native 4K & Hor+ Ultrawide (`21:9` / `32:9` / `16:10`).

</td>
<td width="50%" valign="top">

### 🎮 Dual Version (`1.4.0` + `1.0.0`) & 4-Player Split-Screen
Supports both **Fast Fusion `v1.4.0` (Pure Update)** and **`v1.0.0` (Launch Release)** automatically in one runtime (`libffrt.a`), with 4-player local split-screen controllers (`P1`–`P4`), per-player button layouts, HD Rumble, and motion sensors.

### 🖥️ Native Windows Setup Wizard, Linux AppImage & Rust `FFLauncher`
Install cleanly on Windows with **`Full-Setup-Wizard.exe`** or **`Portable-StandAlone.zip`**, or run natively on **Linux & Steam Deck** via the self-contained **`x86_64.AppImage`** (Steam Runtime 3 Sniper glibc 2.31, zero Python/Proton, bundled AMD FSR 4.1.2 INT8 Lite / 3.1.6 bridge). The native Rust `FFLauncher` verifies `.nup` or folder dumps, mounts `.nup` RomFS in-place with zero duplication, compiles `ff` with live Ninja progress, and includes **1-click Shader Prewarming**.

### 🛡️ Universal SSE4.2 Runtime & Locale Safety
Shipped `libffrt.a` targets universal **`x86-64-v2` (SSE4.2)** with runtime CPUID-gated AVX preemption so older CPUs never hit illegal-instruction crashes, while client builds automatically tune generated code for your CPU. Game Language clamps cleanly to Fast Fusion's 6 shipped languages (`en-US`, `ja`, `fr`, `de`, `it`, `es`).

</td>
</tr>
</table>

## 📊 Status

| Area | State |
|---|---|
| Boot, menus, vehicle select, Fusion Shop | ✅ Working (1:1 ortho preview framing) |
| Races (full HUD, skybox, lighting, reflections, AI) | ✅ Locked 60.0 FPS at 1080p, 1440p, 4K & Ultrawide |
| Track loading & in-race frame pacing | ✅ Fixed in `0.2.0` (66× faster loads, 0 in-race spikes) |
| Game versions (`1.4.0` Pure Update & `1.0.0` Base) | ✅ Both supported & SHA-256 verified |
| Vulkan 1.4 Fast-Path & Vulkan 1.3 fallback | ✅ Automatic runtime detection (`NS2_VK14=0\|1`) |
| 4-player local split-screen, HD Rumble, Gyro | ✅ Working |
| Online play | ❌ Not supported, by design |

## 🚀 Quick start

**1. Install FF-SlowSeparation**

Download the latest **`0.3.0`** release from the **[Releases page](https://github.com/STS78721/SlowSeparation/releases)**:
- **Windows:** Run **`SteelTemple-FF-SlowSeparation-0.3.0-Full-Setup-Wizard.exe`** (no administrator rights needed), or extract **`Portable-StandAlone.zip`**.
- **Linux & Steam Deck:** Download **`SteelTemple-FF-SlowSeparation-0.3.0-x86_64.AppImage`**, mark it executable (`chmod +x`), and launch it directly (Desktop Mode or added as a Non-Steam Game in SteamOS Gaming Mode).
- Upgrading from `0.2.0` or Alpha `0.1.x` on Windows? Run **`Full-Setup-Wizard.exe`** or extract **`Update.zip`** over your existing folder — your `profile/` saves and `ff.ini` settings are preserved untouched.

**2. Set up from your Fast Fusion `1.4.0` or `1.0.0` dump**

Open **`FFLauncher.exe`** → **Setup & Build**, then pick your `.nup` container (**Pick .NUP**) or extracted dump folder (**Pick Folder** containing `exefs/` + `romfs/`).

Click **RUN SETUP & BUILD GAME**. `st-recomp.exe` verifies all 6 ExeFS SHA-256 hashes (automatically detecting `v1.4.0` Pure Update or `v1.0.0` base), packs RomFS, lifts all 4 ARM64 modules (`main`, `subsdk0`, `subsdk1`, `sdk`), and compiles + links `ff.exe` natively on your PC.

> [!TIP]
> **1-Click Shader Prewarming:** After building `ff.exe`, click **PREWARM SHADERS** in `FFLauncher`. It runs a short 24-second muted warm route on a temporary scratch profile (never touching your saves) to record exact menu/vehicle/race shaders, translates them with Pure-Rust `st-sm86-spirv`, and runs `ff.exe --prepare-shaders` to warm all Vulkan Graphics Pipeline Libraries into your GPU driver cache (~100 ms).

**3. Race:** click **PLAY FAST FUSION** (or run `ff.exe`).

## 🖥️ Requirements

| | Minimum | Recommended |
|---|---|---|
| OS | Windows 10 64-bit / Linux x86-64 (glibc 2.31+) | Windows 11 64-bit / SteamOS (Steam Deck) or modern Linux |
| CPU | x86-64 with SSE4.2 (`x86-64-v2`) | 8+ cores with AVX2 (`x86-64-v3`) |
| GPU | Vulkan 1.3, 6 GB VRAM | Vulkan 1.4 GPU (NVIDIA RTX 30/40/50 or AMD RX 6000/7000/9000), 8+ GB VRAM (12+ GB for 4K) |
| RAM | 16 GB | 32 GB |
| Disk | ~15 GB free during setup | NVMe SSD |

## ⚙️ Settings

Press **F1** / **Esc** (or **PS / Touchpad / Guide**, or **Minus + Plus**) in game, or configure before launch in **`FFLauncher.exe`**. Settings save to `ff.ini` next to `ff.exe` (template: [`ff.ini.example`](ff.ini.example)), and any option can also be overridden with `NS2_` / `TOTK_` environment variables.

| Setting | Values | Notes |
|---|---|---|
| `[graphics] resolution` | `original` · `720` · `900` · `1080` · `1440` · `2160` · `2560x1080` · `3440x1440` · `5120x1440` | Internal 1:1 frame size (including native Hor+ Ultrawide). Restart to apply. |
| `[graphics] aniso` | `game` · `2` · `4` · `8` · `16` | Minimum anisotropic filtering on track surfaces. |
| `[performance] vk14` | `1` · `0` | Automatic Vulkan 1.4 fast-path (`0` forces Vulkan 1.3). |
| `[display] res_hook` | `1` · `0` | Fast Fusion 1:1 resolution hooks (`0` keeps console half-size race render). |
| `[language] menu_theme` | `fusion` · `light` · `dark` | F1 settings menu theme. |

## 🔧 Under the hood

```mermaid
flowchart LR
    A["Your dump (.nup or exefs + romfs)"] --> B["st-recomp.exe (Rust)<br/>SHA-256 verify + ARM64 lifter"]
    B --> C["Generated C (76,726 funcs)"]
    C --> D["Bundled LLVM Clang + Ninja"]
    E["libffrt.a (SSE4.2)<br/>NVN 2 on Vulkan 1.4/1.3,<br/>Horizon OS, F1 menu"] --> F["ff.exe"]
    D --> F
    A --> G["st-recomp pack-romfs<br/>RomFS image"] --> F
    H["st-sm86-spirv (Rust)<br/>SM86 to SPIR-V"] --> F
```

- **CPU:** Fast Fusion's ARM64 modules (`main`, `subsdk0`, `subsdk1`, `sdk`) are statically lifted to C by `st-recomp.exe` in under a second; [`runtime/`](runtime/) supplies Horizon OS services, memory management, audio, 4-player input, and the settings UI.
- **GPU:** Switch 2 NVN 2 commands translate onto **Vulkan 1.4** (automatic fallback to Vulkan 1.3) with Graphics Pipeline Libraries, Pure-Rust Ampere (`SM86`) SPIR-V compilation (`st-sm86-spirv`), GPU block-linear deswizzling, AMD FSR 1.0, and frame pacing.
- **Resolution & Ultrawide:** [`runtime/resolution.c`](runtime/resolution.c) hooks both `v1.4.0` and `v1.0.0` canvas setters, camera frame-buffer scaling, render-target builders, DLSS setup, and pool sizing (`video:buffers`), with span-cached memory checks (`plat_mem_readable_span`) for zero-stall texture allocation.
- **Release versioning:** [`VERSION`](VERSION) drives the version label across the Setup Wizard, `FFLauncher`, Windows Installed Apps, Linux AppImage, and the F1 menu (`0.3.0`), alongside [`CHANGELOG.md`](CHANGELOG.md).

## 🙏 Credits & licence

Part of the SteelTemple recomp family alongside **[SkywardTears](https://github.com/STS78721/SkywardTears)**, **[WildWinds](https://github.com/STS78721/WildWinds)**, **[MKW-THWOMP](https://github.com/STS78721/MKW-THWOMP)**, **[YATMB](https://github.com/STS78721/YATMB)**, **[MTF-ShadowRacket](https://github.com/STS78721/MTF-ShadowRacket)**, **[OOT-MASTERSWORD](https://github.com/STS78721/OOT-MASTERSWORD)**, **[dkb-BANANAS](https://github.com/STS78721/dkb-BANANAS)**, **[ORBIT](https://github.com/STS78721/ORBIT)**, **[SUNHOUND](https://github.com/STS78721/SUNHOUND)**, **[SMBWONDERBLOOM](https://github.com/STS78721/SMBWONDERBLOOM)**, **[BYEGUIDE](https://github.com/STS78721/BYEGUIDE)**, **[SteelTempleSanctum](https://github.com/STS78721/SteelTempleSanctum)**, and **[totk-pc-recomp-SteelTempleBuild](https://github.com/STS78721/totk-pc-recomp-SteelTempleBuild)**. Built on **SteelTemple-RS** (`st-recomp`, `st-sm86-spirv`, `st-launcher`), **Universal NS2 to PC**, **TotK Recomp**, **Eglantine** (Ampere SM86 shader lowering), **Ryujinx**, **MacNativeGames**, **SDL3**, **Dear ImGui**, **Vulkan Memory Allocator (VMA)**, **NVIDIA Streamline SDK**, **AMD FidelityFX SDK 2.4.0** (FSR 4 / 3.1 / FSR-FG & `ffx-vk-linux`), **Intel XeSS SDK** (XeSS / XeSS-FG / XeLL), **MAKO Spatial Scaler**, **libopus**, **libvpx**, **dav1d**, and **zstd**.

Licensed under the **GNU GPL v3 or later** (see [`LICENSE`](LICENSE)); permissive and third-party notices are preserved in [`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md).

---

<div align="center">

<sub>Fast Fusion is a trademark of its respective owners (Shin'en Multimedia). Nintendo Switch 2 is a trademark of Nintendo. This is an unofficial non-commercial fan research project, not affiliated with or endorsed by either. Please support the official release.</sub>

</div>
