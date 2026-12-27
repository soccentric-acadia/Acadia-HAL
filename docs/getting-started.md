# Getting started with Acadia-HAL

## Prerequisites

- make and Docker, usable without sudo. `make setup` checks this and installs the buildx plugin if missing.

## Build

```bash
make setup
make build            # Docker cross-build, ARM64
make docker-package   # DEB and IPK packages
```

## Run

```bash
make list
make run-a IP_A=<device-ip>   # deploy and run test apps on a device
```

## Test

```bash
make test   # CTest in Docker, ARM64 via QEMU
```

## Troubleshooting

No known issues recorded.
