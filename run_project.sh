#!/usr/bin/env bash
set -euo pipefail

# Find MATLAB if it is not already in PATH
if ! command -v matlab >/dev/null 2>&1; then
    MATLAB_BIN="$(find /opt/matlab /opt/MATLAB /usr/local/MATLAB -maxdepth 3 -path "*/bin/matlab" -type f -executable 2>/dev/null | head -n 1 || true)"
    if [[ -n "$MATLAB_BIN" ]]; then
        export PATH="$(dirname "$MATLAB_BIN"):$PATH"
    else
        echo "Error: MATLAB executable not found. Add it to your PATH and rerun." >&2
        exit 1
    fi
fi

# Move to the project root directory (where this script is located)
PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$PROJECT_DIR"

# Since we'll need to move the matlab file from src/, for the cleanness of the repositoy here we state:
# always move visualization.m back to src/ when the script exits
cleanup() {
    for soil in "1st soil" "2nd soil" "3rd soil"; do
        if [[ -f "$PROJECT_DIR/data/$soil/visualization.m" ]]; then
            mv "$PROJECT_DIR/data/$soil/visualization.m" "$PROJECT_DIR/src/"
        fi
    done
}
trap cleanup EXIT

# Create output directories 
mkdir -p results

#
# FIRST SOIL
#

printf "\nMODELIZING THE FIRST SOIL\n"

# Enter into the specific soil's "data" directory, like this the programs read from and write into it dirctly
cd "data/1st soil"

echo "=== 1) 1. Running estimparam.py ==="
python3 ../../src/estimparam.py

echo "=== 1) 2. Running compiled C program from bin/ ==="
../../bin/computation

# Moving the MatLab file into the current data folder temporally, otherwise it can't read the .csv files
mv ../../src/visualization.m .
echo "=== 1) 3. Running visualization.m with MATLAB ==="
matlab -batch "run('visualization.m');"

# Move final outputs to results
mv -f vertical_concentration_profile.png ../../results/1_vertical_concentration_profile.png
mv -f water_absorption.mp4.avi ../../results/1_water_absorption.mp4.avi

#
# SECOND SOIL
#

printf "\nMODELIZING NOW THE SECOND SOIL\n"

# Changing to the new data directory ("2nd soil")
cd "$PROJECT_DIR/data/2nd soil"

echo "=== 2) 1. Running estimparam.py ==="
python3 ../../src/estimparam.py

echo "=== 2) 2. Running compiled C program from bin/ ==="
../../bin/computation

# Moving again the MatLab file into the current data folder temporally
mv "../1st soil/visualization.m" .
echo "=== 2) 3. Running visualization.m with MATLAB ==="
matlab -batch "run('visualization.m');"

# Move final outputs to results
mv -f vertical_concentration_profile.png ../../results/2_vertical_concentration_profile.png
mv -f water_absorption.mp4.avi ../../results/2_water_absorption.mp4.avi

#
# THIRD SOIL
#

printf "\nMODELIZING NOW THE THIRD SOIL\n"

# Changing to the new data directory ("3rd soil")
cd "$PROJECT_DIR/data/3rd soil"

echo "=== 3) 1. Running estimparam.py ==="
python3 ../../src/estimparam.py

echo "=== 3) 2. Running compiled C program from bin/ ==="
../../bin/computation

# Moving again the MatLab file into the current data folder temporally
mv "../2nd soil/visualization.m" .
echo "=== 3) 3. Running visualization.m with MATLAB ==="
matlab -batch "run('visualization.m');"

# Move final outputs to results
mv -f vertical_concentration_profile.png ../../results/3_vertical_concentration_profile.png
mv -f water_absorption.mp4.avi ../../results/3_water_absorption.mp4.avi

echo "=== Shell completed ==="
