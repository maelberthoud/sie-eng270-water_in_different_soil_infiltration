# How the composition of a semi saturated soil affects water infiltration inside it.

## Project Description

This project studies how the physical composition of a semi-saturated soil affects the infiltration of pure water in its vertical and horizontal transport. Our project aims to model this in a hypothetical volume of 60x60x60 cm of soil.\
To modelize this infiltration, we created a three-dimensional mesh of 30x30x30 nodes spaced 2 cm apart. We based our physical model on the Richard's equation, which describes the movement of water in an unsaturated porous medium. To solve it we needed some specific hydraulic parameters, which we calculated via a specific library called "Rosetta" in python, then we did the calculation itself in C using Picard iteration and eventually we plotted our data with MatLab.\
Even though we could, we chose not to put the data in a 3D visualization, but rather doing the mean along one of the horizontal axis for the sake of clarity and quantitative and not just qualitative figures. The model visualization is done in a .mp4.avi video of 18 seconds with 9 frames, which corresponds to the first two hours of infiltration. Another graphic we created to help with the analysis of the properties of different soils (e.g. the hydric retention) is the vertical mean water volumetric content profile. Both of the outoputs are written in the results/ folder.\
In our study, and in specifically in the report, we compare three different soils of the Swiss Plateau, but it's correct to point out the fact that these codes are designed for a specific terrain. We have so created a Shell file automatizing the process of concatenating the three modelizations for different soils, but it is in facts the use, three time in a row, of our program. We did this to give the opportunity to the user of getting in the "results/" folder exactly the files (videos and vertical profiles) which we also obtained and used for the analysis in the report. It's, by the way, really simple to change the soils' parameters in the soil_input.txt files inside the specific sub-folders in "data/", we have taken three terrains on the Swiss Plateau, but the code is generally valid under our composition simplifications. In addition to this, the shell is also intuitivly modular. If the user wanted to compare one more soil (ore several more), he would just need to duplicate one sub-folder in "data/" incrementing the numbering by one, e.g. "4thsoil"), then go into the shell file, copy the code from line 32 to line 58, paste it before the last line and update the numeration of that soil.

### Input files

The program needs, for these three-site analysis, just a .txt file in input named "soil_input.txt" for every soil. They are located into "data/" inside the designated sub-folders called "i-th soil". In them there are the specific soil's parameters separated by commas in this exact order: sand %, silt %, clay %, bulk density [g/cm^3].  

### Output files

The program has, for every soil, two outputs helping the water's infiltration analysis for a specific soil. The first one is a graphic in a .png file showing the evolution of the soil's volumetric water content profile with rapport to z-axis (depth); while the second one is a short video in .mp4.avi format showing the mean water content from the side view, it is therfore a lateral visualization of the infiltration modeling to have an idea of the actual physical distribution of the water.

### Report

The detailed report of this project can be found in "docs/" as a pdf. It precisly describes the used physical model and the exploited numerical approach. In addition to this, there are also shown the visual outputs of this program for differents terrains (so the videos and graphs) as well as their hydraulic and physical analysis.

## Running the program

### Dependencies

The program has been developed and it correctly works on the SIE Linux VDI, which has Linux Ubuntu 20.04.6 as operating system, while the shell used to run "run_project.sh" is GNU Bash.
For the specific code languages:
* The C-compiler needed is GCC 9.4.0;
* The Python version is 3.8.10 two additional packages: "rosetta-soil" (which requires local installation by the user with "pip install rosetta-soil") and "numpy" in its version 1.17.4 (which is in the default "pip list"in the SIE Linux VDI environment);
* MATLAB version is R2021b

### Build

With the shell GNU Bash navigate in the root directory of the repository previously locally downloaded, then compile the C file "computation.c" and place it in 'bin/' with:

gcc -Wall src/computation.c src/VG_Function.c src/load_rosetta_est_params.c -o bin/computation -lm

### Execute

From the project root directory in the GNU Bash terminal you already were in to compile the C file, run the entire pipeline of the project with:

bash run_project.sh

The outputs of the program will appear in the "results/" folder.

## Contributors

Maël Berthoud-dit-Gallon, Giovanni Mora

## Acknowledgments

### Data sources

The only data were the soil's ones. 

We got the compositions of the different soils from: \
The eighth version of the Swiss Soil Information System NABODAT dataset \
May 2026 URL: https://ccsols.ch/fr/gestion-des-donnees/mise-a-disposition-dinformations-pedologiques/swiss-soil-dataset/ \

The soil bulk density was instead obtained from : \
S. Gupta, S. Scheper, and C. Alewell, “Mapping Swiss soil bulk density at 30 m Resolution: Insights from Machine Learning, environmental Covariates, and national data,” International Journal of Applied Earth Observation and Geoinformation, vol. 146, p. 105112, Feb. 2026, doi: 10.1016/j.jag.2026.105112.

### Code

The code was entirely written by us except for a few minor sections: \
\
In the C code we used "Gemini 3.6 Flash" in the explained following ways: \
- we gave it the Picard and SOR methods adapted (by us) from literature in the purpose to show us how to structure a code that would use these method, but NOT to write the entire code ! (since we haven't learned it in our course already) the research of which method to use has been done by reading scientific literature \
- estimating us how many Picards and SOR iteration the code would need \
- showing us how to use the fscanf function to load empirically estimated parameters from the text file \
- the static inline method to use function quickly (in the header file) \
- the idea of a function that avoid numerical degeneration with the clamping method \
\
In the .tex code, we used "Gemini 3.6 Flash" to help us write mathematical functions properly \
\
In the MatLab code we used "Gemini 3.6 Flash" to find some useful fonctions, which we have then written by hand; \
In the shell file we have used "Gemini 3.6 Flash" to help us create the first two loops with the management of MatLab in the Pipeline (the first going from line 5 to line 13 and the second from line 21 to line 28); \
