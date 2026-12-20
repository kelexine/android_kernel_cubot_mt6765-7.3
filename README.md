# android_kernel_cubot_mt6765-7.3

Linux 7.3 kernel tree for Cubot P50 (`marlon`, MediaTek MT6765 / MT6762R).

## Branch

- `marlon-7.3`: active bring-up branch

## Build

Build from the workspace root with `./build-kernel.sh`:

```bash
# Full build (Image, DTBs, modules) + repack boot image
./build-kernel.sh 7.3 build

# Skip modules (faster rebuilds for built-in changes)
NO_MODULES=1 ./build-kernel.sh 7.3 build
```

Toolchain: system LLVM (`/usr/bin/clang`).

## Outputs

- `out-7.3/arch/arm64/boot/Image`
- `out-7.3/arch/arm64/boot/dts/mediatek/mt6765.dtb`
- `out-7.3/arch/arm64/boot/dts/mediatek/cubot_marlon.dtbo`
- `boot_workspace/boot-custom.img`
- `boot_workspace/dtbo-custom.img`

## Commits

- Conventional Commits: `<type>(<scope>): <summary>`
- Sign off commits (`git commit -s`).

## License

SPDX-License-Identifier: GPL-2.0
