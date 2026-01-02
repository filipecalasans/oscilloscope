#!/usr/bin/env bash

THIS_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )"
source "${THIS_DIR}/vars.sh"

${THIS_DIR}/stm32-firmware/flash-stm32f3.sh --file "$BUILD_OUTPUT/src/scope.bin"

