# Changelog

Notable changes to this repository, newest first.

## Unreleased

- Add the proprietary license notice, contributing guide, security policy and this changelog.
- docs: hardware bring-up matrix per module (IVV-007)
- tests: registry parity test — HAL server registry matches modules.yaml and every module exposes modes/version (IVV-008)
- proto: client_service.proto adds OtaUpdate (Server->Client) and OtaStatus (Client->Server) (IVV-020)
- docs: add client-server-contract.md (ownership, terminal batch mapping, live-run SSE); correct proto counts in protos/README (IVV-047, IVV-068)
- proto: ModuleInfo.modes advertises each module's declared execution modes; HAL server generates the modes table from registry/modules.yaml at configure time (IVV-005)

## 2026-12-27

- Standardise README and add getting started guide and system diagram

## 2026-12-23

- Write the company name as SOCCENTRIC
- Switch license from MIT to AGPL-3.0, with a production license option

## 2026-12-04

- build: no-sudo setup target; basecamp runs make only
- ci: install docker-buildx for BuildKit builds [skip ci]
- ci: set up Basecamp pipeline for a clean runner [skip ci]
- ci: tailor Basecamp pipeline to repo build flow [skip ci]
- build: make 'help' the default target

## 2026-12-03

- Remove .github folder [skip ci]
- Add Basecamp pipeline [skip ci]

## 2026-12-02

- build: make the Docker build the default make target

## 2026-12-01

- Initial public release of Acadia-HAL
