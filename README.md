# android_kernel_cubot_mt6765-7.3

Linux 7.3 kernel tree for Cubot P50 (`marlon`, MediaTek MT6765 / MT6762R).

## Branch

- `marlon-7.3`

## Requirements

- `clang`, `lld`, and LLVM binutils (`LLVM=1`, >= `17.0.1`)
- `aarch64-linux-gnu-` cross-compiler prefix (`CROSS_COMPILE`) if needed by host tools
- `pahole` (`dwarves`) and development headers (`libelf`, `libdw`, `openssl`) for BTF generation
- Rust toolchain (`rustc` >= `1.85.0`, `rust-src`, `bindgen` >= `0.71.1`)
- Standard kernel build tools (`make`, `bc`, `bison`, `flex`, `python3`)

### Installing dependencies

Debian / Ubuntu:

```bash
sudo apt install clang lld llvm gcc-aarch64-linux-gnu make bc bison flex \
  libssl-dev libelf-dev libdw-dev dwarves python3
```

Arch Linux:

```bash
sudo pacman -S clang lld llvm aarch64-linux-gnu-gcc make bc bison flex \
  openssl libelf dwarves python rust rust-src rust-bindgen
```

Fedora:

```bash
sudo dnf install clang lld llvm gcc-aarch64-linux-gnu make bc bison flex \
  openssl-devel elfutils-libelf-devel elfutils-devel dwarves python3 \
  rust rust-src bindgen-cli
```

If your distro ships older Rust or `bindgen` than required above, install them via `rustup` and `cargo`:

```bash
rustup toolchain install stable --component rust-src
cargo install --locked bindgen-cli
```

## Build

```bash
export ARCH=arm64
export LLVM=1
export CROSS_COMPILE=aarch64-linux-gnu-

make O=out gki_defconfig
scripts/kconfig/merge_config.sh -m -O out out/.config arch/arm64/configs/marlon.fragment
make O=out olddefconfig
make O=out -j$(nproc) Image dtbs modules
```

To skip modules:

```bash
make O=out -j$(nproc) Image dtbs
```

## Outputs

- `out/arch/arm64/boot/Image`
- `out/arch/arm64/boot/dts/mediatek/mt6765.dtb`
- `out/arch/arm64/boot/dts/mediatek/cubot_marlon.dtbo`
- In-tree `.ko` modules under `out/`

## Commits

- Conventional Commits: `<type>(<scope>): <summary>`
- Sign off commits (`git commit -s`).

## License

SPDX-License-Identifier: GPL-2.0
