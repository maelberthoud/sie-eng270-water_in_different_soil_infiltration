#!/usr/bin/env bash
set -euo pipefail

# Move to the project root directory (where this script is located)
PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$PROJECT_DIR"

# Create output directories 
mkdir -p data results

# Enter "data" directory like this the programs read from and write into it dirctly
cd data

echo "=== 1. Running estimparam.py ==="
python3 ../src/estimparam.py

echo "=== 2. Running compiled C program from bin/ ==="
../bin/computation

echo "=== 3. Running visualization.m with MATLAB ==="
matlab -batch "addpath('../src'); run('../src/visualization.m');"

# Move final outputs to results/ and return to project root directory
mv -f ./*.mp4.avi ./*.png ../results/
cd "$PROJECT_DIR"

echo "=== Pipeline completed ==="
