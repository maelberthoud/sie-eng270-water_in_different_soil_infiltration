#!/usr/bin/env bash
set -euo pipefail

# Move to the project root directory (where this script is located)
PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$PROJECT_DIR"

# Create output directories 
mkdir -p data results

# running the code python and move the file .txt to data
echo "=== 1. Running estimparam.py ==="
python3 src/estimparam.py
mv -f ./*.txt data/

# running the executable C and move all files .csv to data
echo "=== 2. Running compiled C program from bin/ ==="
./bin/computation
mv -f ./*.csv data/

# running the matlab file and moving the modelization video and vertical concentration profile 
echo "=== 3. Running visualization.m with MATLAB ==="
matlab -batch "addpath('src'); run('src/visualization.m');"
mv -f ./*.mp4.avi ./*.png results/

echo "=== Pipeline completed ==="