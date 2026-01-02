#!/usr/bin/env bash

# Make sure you first flash the device.

THIS_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )"

source "${THIS_DIR}/vars.sh"

"${THIS_DIR}/stm32-firmware/debug-stm32f3.sh" "$@" "$BUILD_OUTPUT/src/scope.elf"

