#! /bin/bash
#------------------------------------------------------------------------------
# Bash script to execute the Solidity tests by CircleCI.
#
# The documentation for solidity is hosted at:
#
#     https://docs.soliditylang.org
#
# ------------------------------------------------------------------------------
# This file is part of solidity.
#
# solidity is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# solidity is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with solidity.  If not, see <http://www.gnu.org/licenses/>
#
# (c) 2016-2019 solidity contributors.
# ------------------------------------------------------------------------------
set -e

REPODIR="$(realpath "$(dirname "$0")"/..)"

# shellcheck source=scripts/common.sh
source "${REPODIR}/scripts/common.sh"

# This list should always include the earliest version we still support.
# It's the one that differs the most from the latest one and should be tested on every PR.
DEFAULT_EVM_VALUES=(
    constantinople
    istanbul
    berlin
    london
    paris
    shanghai
    cancun
    osaka
    amsterdam
    bogota
    @future
)

# Deserialize the EVM_VALUES array if it was provided as argument or
# set EVM_VALUES to the default values.
IFS=" " read -ra EVM_VALUES <<< "${1:-${DEFAULT_EVM_VALUES[@]}}"

DEFAULT_EVM=osaka
OPTIMIZE_VALUES=(0 1)

# We shift the batch index so that long-running tests
# do not always run in the same executor for all EVM versions
INDEX_SHIFT=0
for OPTIMIZE in "${OPTIMIZE_VALUES[@]}"
do
    for EVM in "${EVM_VALUES[@]}"
    do
        ENFORCE_GAS_ARGS=""
        [ "${EVM}" = "${DEFAULT_EVM}" ] && ENFORCE_GAS_ARGS="--enforce-gas-cost"
        # Tests that do not depend on any options, such as the Keccak256 suite or the SMTChecker tests,
        # are run only once on the first iteration of this loop as they produce deterministic results
        # regardless of the EVM version, or any other inputs.
        DISABLE_NOOPTIONS=""
        [ "${INDEX_SHIFT}" != "0" ] && DISABLE_NOOPTIONS="-t !@nooptions"

        EVM="$EVM" \
        OPTIMIZE="$OPTIMIZE" \
        SOLTEST_FLAGS="$SOLTEST_FLAGS $ENFORCE_GAS_ARGS" \
        BOOST_TEST_ARGS="$DISABLE_NOOPTIONS" \
        INDEX_SHIFT="$INDEX_SHIFT" \
        "${REPODIR}/.circleci/soltest.sh"

        # SMTChecker tests are skipped after the first iteration by @nooptions,
        # so run the EVM-gated frame-transaction SMT tests on their target versions.
        if [ "${OPTIMIZE}" = "0" ] && [ "${CIRCLE_NODE_INDEX:-0}" = "0" ] &&
            [[ " ${SOLTEST_FLAGS:-} " != *" --no-smt "* ]] &&
            { [ "${EVM}" = "bogota" ] || [ "${EVM}" = "@future" ]; }
        then
            IFS=" " read -r -a SOLTEST_FLAGS_ARR <<< "${SOLTEST_FLAGS:-}"
            "${REPODIR}/build/test/soltest" -l test_suite \
                --color_output=no \
                --show_progress=yes \
                --logger="JUNIT,error,test_results/${EVM}_frame_smt.xml" \
                --logger=HRF,error,stdout \
                -t smtCheckerTests/frame_transactions \
                -- --evm-version="$EVM" "${SOLTEST_FLAGS_ARR[@]}"
        fi

        INDEX_SHIFT=$((INDEX_SHIFT + 1))
    done
done
