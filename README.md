# android_kernel_cubot_mt6765-7.3

Linux 7.3 kernel tree for Cubot P50 (`marlon`, MediaTek MT6765 / MT6762R).

## Branch

- `marlon-7.3`: active bring-up branch

## Build

The Marlon configuration is a fragment on top of `gki_defconfig`. Build from
the workspace root with LLVM and an AArch64 cross-toolchain:

```bash
# Initialize the MySU submodule required by the Marlon Kconfig.
git submodule update --init --recursive

make -C . O=out-7.3 ARCH=arm64 gki_defconfig

scripts/kconfig/merge_config.sh -m -O out-7.3 \
  out-7.3/.config arch/arm64/configs/marlon.fragment

make -C . O=out-7.3 ARCH=arm64 olddefconfig

make -C . O=out-7.3 -j"$(nproc)" ARCH=arm64 LLVM=1 LLVM_IAS=1 \
  CROSS_COMPILE=aarch64-linux-gnu- Image dtbs modules
```

For example, on Debian/Ubuntu the required packages include `clang`, `lld`,
`llvm`, `make`, `bc`, `bison`, `flex`, `libelf-dev`, `libssl-dev`, and
`gcc-aarch64-linux-gnu`. Use the matching `CROSS_COMPILE` prefix if your
cross-compiler has a different name.

The output directory is `out-7.3/`. To rebuild after changing configuration
or source files, rerun `olddefconfig` when configuration inputs changed,
then rerun the final `make` command.

## Outputs

- `out-7.3/arch/arm64/boot/Image`
- `out-7.3/arch/arm64/boot/dts/mediatek/mt6765.dtb`
- `out-7.3/arch/arm64/boot/dts/mediatek/cubot_marlon.dtbo`
- `out-7.3/arch/arm64/boot/dts/mediatek/cubot_marlon.dtb`

## Commits

- Conventional Commits: `<type>(<scope>): <summary>`
- Sign off commits (`git commit -s`).

## License

SPDX-License-Identifier: GPL-2.0
