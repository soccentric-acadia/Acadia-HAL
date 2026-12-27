# Acadia-HAL

## Overview

Acadia-HAL is the C++ hardware abstraction and test library for the Raspberry Pi 5 / CM5 platform, with one module per peripheral under `src/`. It also holds the Protocol Buffer and gRPC definitions for those modules in `protos/`.

## How it fits

![How Acadia-HAL fits in](docs/diagrams/system.drawio.svg)

Acadia-Client compiles against the library. Acadia-Server and Acadia-PySDK generate their gRPC code from `protos/`, and meta-acadia builds it into the device image.

## Getting started

See [Getting started](docs/getting-started.md).

## License

Dual licensed: AGPL-3.0-only (see [LICENSE](LICENSE)), or a production license for closed-source products (contact info@soccentric.com). Third-party code keeps its own license.
