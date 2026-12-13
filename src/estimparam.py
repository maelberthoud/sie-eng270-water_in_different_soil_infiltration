# estimation of the soil hydraulic parameters for the Mualem-van Genuchten model of unsaturated soil hydraulic properties

from rosetta import rosetta

#Entering composition of thesoil of interest in terms of sand, silt and clay as percentages. Plus its bulk density [g/cm^3]
sand = 18.0
silt = 30.0
clay = 52.0
b_dens = 1.25 # since every soil of interest is in the swiss plateau, we keep the same value that's stands right for the swiss plateau

# Input soil data of our spot: [sand %, silt %, clay %, bulk density [g/cm^3]]
soil_data = [sand, silt, clay, b_dens]

# Run Rosetta version 3 estimation
mean_params, stdev_params, model_codes = rosetta(3, soil_data)

# the outputs are 1) the parameters we are looking for (as a list of lists, a matrix)
#                 2) the standard deviations of these parameters;
#                 3) an arrey with the type of intern model used by Rosetta to calculate them.



print("Estimated Parameter Means:", "\n")

for param in mean_params[0]:
    print(param, "\n")

# the parameters are, in order, 1) theta_r, Residual volumetric water content [cm^3/cm^3]
#                               2) theta_s, Saturated volumetric water content [cm^3/cm^3]
#                               3) alpha, Retention shape parameter [1/cm]
#                               4) n(n_par), 
#                               5) Ksat, Saturated hydraulic conductivity [cm/day]
#                               6) K0, Unsaturated hydraulic conductivity matching point [cm/day]
#                               7) L, Unsaturated conductivity exponent


# creating .txt file for code in C

with open("rosetta_parameters_3.txt", mode="w", encoding="utf-8") as f:
    for i, param in enumerate(mean_params[0]):
        if i == 0:
            f.write(str(param) + ", ")
        elif i == len(mean_params[0]) - 1:
            f.write(str(param))
        else:
            f.write(str(param) + ", ")