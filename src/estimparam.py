### estimation of the soil hydraulic parameters for the Mualem-van Genuchten model of unsaturated soil hydraulic properties

from rosetta import rosetta, SoilData

# reading from the imput file "soil_input.txt" the values of soil composition:
# input soil data of our spot: [sand %, silt %, clay %, bulk density [g/cm^3]]
with open("soil_input.txt", "r") as f:
    soil_data = [float(x) for x in f.read().replace(",", " ").split()]

soil_data = SoilData.from_array([soil_data])

# Run Rosetta version 3 estimation
mean_params, stdev_params, model_codes = rosetta(3, soil_data)

# the outputs are 1) the parameters we are looking for (as a list of lists, a matrix)
#                 2) the standard deviations of these parameters;
#                 3) an arrey with the type of intern model used by Rosetta to calculate them.


# the parameters are, in order, 1) theta_r, Residual volumetric water content [cm^3/cm^3]
#                               2) theta_s, Saturated volumetric water content [cm^3/cm^3]
#                               3) alpha (log10 based), Retention shape parameter [1/cm]
#                               4) n (or n_par) (log10 based) [-]
#                               5) Ksat (log10 based), Saturated hydraulic conductivity [cm/day]

#transforming into non-log10 base

mean_params[0][2] = 10**mean_params[0][2]
mean_params[0][3] = 10**mean_params[0][3]
mean_params[0][4] = 10**mean_params[0][4]

# creating .txt file for code in C
with open("rosetta_parameters.txt", mode="w", encoding="utf-8") as f:
    for i, param in enumerate(mean_params[0]):
        if i == 0:
            f.write(str(param) + ", ")
        elif i == len(mean_params[0]) - 1:
            f.write(str(param))
        else:
            f.write(str(param) + ", ")
