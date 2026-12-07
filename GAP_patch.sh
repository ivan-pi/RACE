#!/bin/sh
# Mark two explicit template specialisations in GAP's platform_atomics.h as
# inline, so that the header can be included from several translation units.
#
# Uses `sed -i.bak`, which GNU sed and BSD/macOS sed both accept
# (plain `sed -i "expr"` is GNU-only: BSD sed takes the expression as the
# backup suffix and fails).
set -e

GAP_folder=$1
fileToPatch=${GAP_folder}/src/platform_atomics.h
cp "${fileToPatch}" "${GAP_folder}/src/platform_atomics.h.unpatched"

for sig in "bool compare_and_swap(float &x," "bool compare_and_swap(double &x,"; do
    toPatchLine=$(grep -n "${sig}" "${fileToPatch}" | cut -d":" -f1 | head -n1)
    if [ -n "${toPatchLine}" ]; then
        sed -i.bak "$((toPatchLine-1))s@template<>@template<> inline@g" "${fileToPatch}"
        rm -f "${fileToPatch}.bak"
    fi
done
