# Acadia-HAL

C++17 hardware abstraction and test library for Raspberry Pi 5 and Compute Module 5.

Acadia-HAL has one module per hardware area, such as GPIO, storage or cameras. Each module reads the Linux device files and system interfaces, runs a set of checks and returns results in one common format. Acadia-Client links the library to test a device. The repository also holds the Protocol Buffer and gRPC definitions that Acadia-Server and Acadia-PySDK use.

## Features

- 54 hardware modules, each built as its own library and with its own test program
- One combined library (`acu_full_test`), static and shared
- Four run modes: once, for a fixed time, continuously, or until a condition is met
- 54 module message definitions and two gRPC services in `protos/`
- `hal_server`, a gRPC server that runs the modules on request, with optional TLS
- A CMake package, `acadia-hal`, for use with `find_package`
- A tool that checks every deployed program over SSH (`validate/`)
- DEB and IPK packages

## Status

No test result from a physical board is recorded in this repository. A successful build does not show that a peripheral works. Device paths, drivers and wiring need checking on your own board.

Known gaps:

- **Test programs return success even when a check fails.** A passing `make test` only means the programs ran. Read the result tables.
- **`make run-a` and `make run-b` are broken.** They look in `/tmp/acu-test`, but `make deploy-a` copies to `/opt/acadia/hal/1.0`. Start the programs over SSH instead (see [On a device](#on-a-device)).
- **The systemd service scripts do not work with the Docker build.** `install-service.sh` and `run.sh` expect a native build in `build/native/`, which no make target creates.
- **Code checks do not run.** The build image has no cppcheck, clang-format or Doxygen, so `make cppcheck`, `make format` and `make doc` fail. `make lint` only prints a message.
- **No RPM packages.** The build image does not contain `rpmbuild`, so `make docker-package-rpm` fails.

## Supported hardware

Raspberry Pi 5 and Compute Module 5 (Broadcom BCM2712). Device paths and limits are in `src/platform_rpi5.h`. Some modules need an add-on, such as the Sense HAT, a PoE HAT or an accelerator.

## Modules

| Area | Modules |
|---|---|
| Compute and media | `cpu`, `gpu`, `system_memory`, `deep_learning_accelerator`, `vision_accelerator`, `video_encode_decode` |
| Camera, display and audio | `camera_interfaces`, `camera_module3`, `mipi_csi`, `display_interfaces`, `mipi_dsi`, `hdmi`, `audio_interfaces` |
| Buses and I/O | `gpio`, `i2c`, `spi`, `uart`, `rs485`, `can_bus`, `pwm_output`, `analog_input`, `communication_interface`, `external_connector`, `serializer_deserializer`, `mcu_interface` |
| Network | `ethernet`, `ethernet_switch`, `wifi`, `bluetooth` |
| Storage and expansion | `storage`, `emmc`, `nvme`, `sd_card`, `usb`, `pcie` |
| Sensors | `environmental`, `imu`, `accelerometer`, `gnss`, `sense_hat` |
| Power, heat and time | `power_management`, `battery`, `poe_hat`, `thermal_management`, `fan`, `clock_and_timing`, `rtc` |
| Safety and system | `watchdog_and_reset`, `functional_safety`, `reliability`, `security_features`, `system_integration`, `software_interface`, `debug_and_development_interfaces` |

Sources are in `src/`, and each module's program is named `test_<module>`, for example `test_gpio`.

## Quick start

You need:

- A Linux host with Docker (usable without `sudo`), GNU Make and Git
- Network access for the first build, which creates the build image

```bash
git clone https://github.com/soccentric-acadia/Acadia-HAL.git
cd Acadia-HAL
make setup    # check Docker, add buildx and ARM64 emulation
make build    # build everything in Docker
make list     # list the built programs
```

Everything is built for 64-bit ARM. On an x86 host this uses emulation, so it is slow. The programs need system libraries at least as new as those in Ubuntu 22.04. Libraries are written to `build/cross/lib/` and programs to `build/cross/bin/`.

## On a device

Set up SSH key login for the device first. The user needs write access to `/opt/acadia/hal`.

```bash
export ACADIA_TARGET_USER=<user>
export ACADIA_TARGET_SSH_KEY=<path-to-key>
make deploy-a IP_A=<device-ip>
ssh <user>@<device-ip> /opt/acadia/hal/1.0/bin/test_gpio
```

The Makefile only checks that `ACADIA_TARGET_SSH_KEY` is set. It does not pass the key to `ssh`, so load it in your SSH agent or use a default key. Set `ACADIA_DEPLOY_ROOT` to use another folder. Deploying replaces the folder for that version.

Module test programs accept these arguments:

| Arguments | What it does |
|---|---|
| none, or `one-shot` | Run every check once |
| `monitoring [interval_ms]` | Repeat until Ctrl+C |
| `long-term <interval_ms> <duration>` | Repeat for a fixed time, such as `30s` or `2h` |
| `monitor-test <interval_ms> <duration>` | The same, with temperature, clock and memory readings |
| `event <poll_ms> <criteria> [max_duration]` | Report when a condition is met, such as `any-fail` |

Optional settings on the device:

| Variable | Purpose |
|---|---|
| `ACADIA_UART_TEST_PORT` | Port for the UART loopback test; skipped if not set |
| `ACADIA_UART_TEST_PORTS` | Comma-separated ports for the communication test |
| `ACADIA_RS485_UART` | RS-485 port (default `/dev/ttyAMA0`) |
| `ACADIA_BURNIN_SECONDS` | Length of the burn-in check, up to 3600 (default 5) |

### gRPC server

`hal_server` offers the modules as `hal.HalService`, defined in [protos/hal_service.proto](protos/hal_service.proto). The device needs the gRPC and Protocol Buffers libraries. Give the listen address as the argument:

```bash
/opt/acadia/hal/1.0/bin/hal_server 127.0.0.1:50051
```

Set `HAL_TLS_CERT` and `HAL_TLS_KEY` to use TLS, and `HAL_TLS_CA` to also require client certificates. Configure both before you let other machines connect.

## Use the library

With Acadia-HAL installed, use its CMake package:

```cmake
find_package(acadia-hal CONFIG REQUIRED)
target_link_libraries(my_app PRIVATE acadia-hal::acu_full_test)
```

Acadia-Client does this, and builds from a checkout next to it when the package is not installed.

Each module has a class, such as `GpioTesting` in `gpio_lib/gpio_lib.h`. Create one and call `runTests(TestMode::SINGLE_SHOT, callback)`; the callback receives the list of results.

### Packages

`make docker-package` writes `acadia-hal_1.0_arm64.deb` and a matching `.ipk` to `build/cross/`. The IPK file is the same package under another name. Packages contain the libraries, headers, test programs and `hal_server`. They do not list gRPC and Protocol Buffers as dependencies, so install those yourself.

## Commands

| Command | Purpose |
|---|---|
| `make setup` | Check Docker, add buildx and ARM64 emulation |
| `make build` | Build in Docker |
| `make test` | Build and run all tests in Docker |
| `make list` | List the built programs |
| `make deploy-a IP_A=<ip>` | Build and copy to a device (`deploy-b` and `IP_B` for a second one) |
| `make docker-package` | Build the DEB and IPK packages |
| `make ci` | Run the pipeline stages from `.basecamp.yml` |
| `make clean` | Remove `build/` |
| `make help` | List every target |

If you change `docker/Dockerfile`, run `make -C docker build`. The other targets reuse an existing image.

## Testing

```bash
make test
```

This runs every test program with CTest under ARM64 emulation. Most modules need real hardware, so their results only count on a device.

Two checks need only Python and Bash:

```bash
python3 scripts/validate-registry.py   # every module has code, a test and a definition
./scripts/verdict-integrity-gate.sh    # no new tests that can only pass
```

To run every deployed program on a device and collect a report, use the validator. It reads the result tables, so it does find failed checks:

```bash
python3 validate/run_validation.py --mode ssh --host <user>@<device-ip> \
  --bin-dir /opt/acadia/hal/1.0/bin
```

Reports are written to `validate/reports/`. See [validate/README.md](validate/README.md) for the options.

## Repository layout

| Path | Contents |
|---|---|
| `src/` | Modules, shared base classes and platform constants |
| `protos/` | Message and service definitions, module list, gRPC server and client |
| `tests/` | One test program per module, and tests for shared code |
| `docker/` | Build image |
| `cmake/` | Packaging helpers |
| `validate/` | Validator that runs over SSH |
| `scripts/` | Module list and test checks |

`build/` is created by the build and is not committed.

## How it fits

![How Acadia-HAL fits in](docs/diagrams/system.drawio.svg)

- [Acadia-Client](https://github.com/soccentric-acadia/Acadia-Client) links the library and runs the modules on the device.
- [Acadia-Server](https://github.com/soccentric-acadia/Acadia-Server) generates its gRPC code from `protos/`.
- [Acadia-PySDK](https://github.com/soccentric-acadia/Acadia-PySDK) generates its Python bindings from `protos/`.
- [meta-acadia](https://github.com/soccentric-acadia/meta-acadia) builds the library into the device image.

## Documentation

- [Getting started](docs/getting-started.md)
- [Interface definitions, and how to add a module](protos/README.md)
- [Changelog](CHANGELOG.md)

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md). Report security problems as described in [SECURITY.md](SECURITY.md), not in a public issue.

## License

Dual licensed: AGPL-3.0-only ([LICENSE](LICENSE)) or a [proprietary license](LICENSE-PROPRIETARY.md). Third-party code keeps its own license.
