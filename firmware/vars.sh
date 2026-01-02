#!/usr/bin/env bash

set -e

source "${THIS_DIR}/stm32-firmware/vars.sh"

THIS_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )"
export BUILD_OUTPUT="${THIS_DIR}/out"
