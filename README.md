This directory contains various build versions for GEM detector with cylinderical geometry. Each build folder (build to build11) corresponds to different GEM foil voltage.
The name of the files inside the build folder points to the voltage setting used and also the gas composition, for ex, "data_ar_co2_30_100_1400_1000.txt" implies gas composition is Ar/Co2 70/30 % and Drift field is 100 V/cm, GEM voltage is 1400V and Induction field is 1000V/cm.
DiffVoltage folder contains the "elemerFEM" solution files for GEM voltage range from 1000V to 2000V, drift field as 100 V/cm and induction field as 1000V/cm.
Lem folder contains the output files of ElmerFEM which are imported in Garfield++.
"CMakeLists.txt" is used by cmake to find various packages required to compile the simulation program and make the program executable on the given system.
"lem.sif" is the solver input file for the "ElmerFEM", it is used to specify different voltages and electric field inside the detector volume.
In every build folder, there are some C++ files, with name starting with "anal", these files are used for analysis of the data collected from the Garfield++ using root.
