// Seedfinder is entirely my idea and was inspired by my personal experiences as a Minecraft speedrunner, as learning about how the game's code works is what got me into coding
// Everything is my own work and problemsolving. I used ChatGPT at certain points when I struggled with the integration of Cubiomes to my codespace, and I have labelled every such usage point
// Everything else comes from everything I learnt from CS50, experiences in computer science class in school, and typical online research
// External Cubiomes library by Cubitect: https://github.com/Cubitect/cubiomes
// Thank you for this wonderful course, CS50x!

#include <stdio.h>
#include <cs50.h>
#include "cubiomes/generator.h" //I used AI assistance here to correctly integrate the cubiomes library into my codespace, I tried on my own and it returned errors so I had to ask what I was doing wrong
#include "cubiomes/biomenoise.h"
#include "cubiomes/util.h"
#include "cubiomes/finders.h"
#include <math.h>

int countBiomes(Generator *g); //declaring the functions to count the biomes, find overworld and nether structures
void analyseBiomes(Generator *g);
void findStructure(Generator *g, long seed, Pos spawn, int structureType, string structureName);
void findNetherStructures(long seed, Pos spawn);

int main(void) //main body of the code that calls the other functions
{
    Generator g;
    setupGenerator(&g, MC_1_16_1, 0); //set to game version 1.16.1, AI notified me that I had to do this when my code wasn't working but i figured out how to do it myself

    long seed = get_long("Enter a Minecraft seed: ");
    applySeed(&g, DIM_OVERWORLD, seed);

    Pos spawn = estimateSpawn(&g, NULL); //starting point
    printf("Estimated spawn: X: %d, Z: %d\n", spawn.x, spawn.z);

    int count = countBiomes(&g);

    printf("Unique biomes found: %d\n", count);
    printf("Minecraft version: %s\n", mc2str(MC_1_16_1));
    analyseBiomes(&g);
    findStructure(&g, seed, spawn, Village, "Village"); //searches for structures
    findStructure(&g, seed, spawn, Desert_Pyramid, "Desert temple");
    findStructure(&g, seed, spawn, Shipwreck, "Shipwreck");
    findStructure(&g, seed, spawn, Ruined_Portal, "Ruined portal");
    findNetherStructures(seed, spawn);
}

int countBiomes(Generator *g) //counts the number of unique biomes
{
    int biomes[121]; //cubiomes uses number ids to refer to unique biomes, so im counting through the ids using an array to check if theyre unique or not
    int count = 0;


    for (int x = -500; x <= 500; x += 100) //samples 121 locations at 100 block intervals
    {
        for(int z = -500; z <= 500; z+= 100)
        {
           int biome = getBiomeAt (g, 1, x, 64, z);
           bool found = false;

           for(int i = 0; i < count; i++) //check if its already counted
           {
                if (biomes[i] == biome)
                {
                    found = true;
                    break;
                }
           }

           if (!found) //only store the biomes that have not already been counted
           {
            biomes[count] = biome;
            count++;
           }
        }
    }
    return count;
}

void analyseBiomes(Generator *g) //identifies the names of detected biomes
{
    bool foundBiomes[256] = {false};

    for (int x= -500; x <= 500; x += 100)
    {
        for (int z = -500; z <= 500; z += 100)
        {
            int biome = getBiomeAt(g, 1,x, 64, z);
            if (biome >= 0 && biome < 256)
            {
                foundBiomes[biome] = true;
            }
        }
    }
    printf("\nBiomes detected: \n"); //converts IDs into their english names, in retrospect i probably could have combined this with countBiomes honestly but im happy with it as it is
    for (int i = 0; i < 256; i++)
    {
        if (foundBiomes[i])
        {
            printf("%s (ID: %d)\n", biome2str(MC_1_16_1, i), i);
        }
    }
}

//used AI in findStructure for help getting the structure configurations correct and understanding that there is a viability check as well
void findStructure(Generator *g, long seed, Pos spawn, int structureType, string structureName) //searches for a specific structure within a 500 block radius of spawn
{
    printf("\n--- Searching for %s ---\n", structureName);
    int count = 0;
    double nearestDistance = -1; //indicates no structure has been found yet
    Pos nearestStructure = {0};

    StructureConfig config;
    if (!getStructureConfig(structureType, MC_1_16_1, &config)) //AI identified this - my program kept crashing because apparently it can sometimes just fail to identify a structure, so this code prevents that by just printing "could not get structure" instead of just infinitely searching for nothing
    {
        printf("Could not get structure configuration.\n");
        return;
    }
    int maxDistance = 500;
    int regionSize = config.regionSize * 16; //chunks to blocks

    int minRegionX = (int) floor((spawn.x - maxDistance) / (double) regionSize); //calculates the coordinates that needs to be checked, i learnt by searching online that floor handles negative coordinates
    int maxRegionX = (int) floor((spawn.x + maxDistance) / (double) regionSize);

    int minRegionZ = (int) floor((spawn.z - maxDistance) / (double) regionSize);
    int maxRegionZ = (int) floor((spawn.z + maxDistance) / (double) regionSize);

    for (int x = minRegionX; x <= maxRegionX; x++) //search each region within coordinates
    {
        for (int z = minRegionZ; z <= maxRegionZ; z++)
            {
            Pos structure;

            if (getStructurePos(structureType, MC_1_16_1, seed, x, z, &structure)) //gets a potential structure location using cubiomes
            {

                if(isViableStructurePos(structureType, g, structure.x, structure.z, 0)) //AI notified me that i should check if the location is viable, but i learnt how to do it myself by reading the cubiomes library
                {
                    double dx = structure.x - spawn.x;
                    double dz = structure.z - spawn.z;
                    double distance = sqrt(dx*dx + dz*dz);

                    if (distance > 500) //excluding anything outside of 500 blocks because its bad for speedrunning
                    {
                        continue;
                    }

                    printf("%s found at X: %d, Z: %d | Distance: %.1f blocks\n",
                        structureName, structure.x, structure.z, distance);
                    count++;

                    if (nearestDistance == -1 || distance < nearestDistance) //updates the nearest structure if there are duplicates
                    {
                        nearestDistance = distance;
                        nearestStructure = structure;
                    }
                }
            }
        }
    }
    printf("\n");
    printf("Total viable %s locations found: %d\n", structureName, count); //displays the total number of structures and closest location

    if (count > 0) //prints any structures or says there arent any
    {
        printf("Nearest %s: X: %d, Z: %d\n",
            structureName, nearestStructure.x, nearestStructure.z);
        printf("Distance from estimated spawn: %.1f blocks\n", nearestDistance);
    }
    else
    {
        printf("No viable %s found in the searched area.\n", structureName);
    }
}

void findNetherStructures(long seed, Pos spawn) //searches for nether structures
{
    Generator nether;
    setupGenerator(&nether, MC_1_16_1, 0); //AI helped me set these three lines up
    applySeed(&nether, DIM_NETHER, seed);

    int entryX = (int) floor(spawn.x / 8.0); //in minecraft the nether's unit of measurement is 8x the overworld, so you have to divide by 8
    int entryZ = (int) floor(spawn.z / 8.0);

    printf("\n--- Searching the Nether ---\n");
    printf("Potential Nether Enter X: %d, Z: %d\n", entryX, entryZ);

    int searchRadius = 500;
    StructureConfig config;
    if (!getStructureConfig(Bastion, MC_1_16_1, &config)) //retrieving bastion configuration, same as the overworld structure one
    {
        printf("Could not find a bastion\n");
        return;
    }
    int regionSize = config.regionSize * 16; //calculates the coordinates we are going to be searching around the nether entry
    int minX = (int) floor((entryX - searchRadius) / (double) regionSize);
    int maxX = (int) floor((entryX + searchRadius) / (double) regionSize);
    int minZ = (int) floor((entryZ - searchRadius) / (double) regionSize);
    int maxZ = (int) floor((entryZ + searchRadius) / (double) regionSize);

    int bastionCount = 0;
    int pairCount = 0;

    for (int x = minX; x <= maxX; x++) //searching for the bastion
    {
        for (int z = minZ; z <= maxZ; z++)
        {
            Pos bastion;
            if(!getStructurePos (Bastion, MC_1_16_1, seed, x, z, &bastion))
            {
                continue;
            }
            if (!isViableStructurePos(Bastion, &nether, bastion.x, bastion.z, 0))
            {
                continue;
            }
            double entryDX = (double) bastion.x - entryX; //calculates the distance between the nether entry and bastion
            double entryDZ = (double) bastion.z - entryZ;
            double entryDistance = sqrt(entryDX * entryDX + entryDZ * entryDZ);

            if (entryDistance > searchRadius)
            {
                continue;
            }
            bastionCount++;
            printf("\nBastion at X: %d, Z: %d, Distance from nether enter: %.1f blocks\n",
                    bastion.x, bastion.z, entryDistance);
            StructureConfig fortressConfig; //for every bastion found, it also looks for fortresses within 320 blocks
            if(getStructureConfig(Fortress, MC_1_16_1, &fortressConfig))
            {
                int fortressRegionSize = fortressConfig.regionSize * 16;

                int fortressMinX = (int) floor((bastion.x - 320) / (double) fortressRegionSize); //calculates the distance from bastion to fortress
                int fortressMaxX = (int) floor((bastion.x + 320) / (double) fortressRegionSize);
                int fortressMinZ = (int) floor((bastion.z - 320) / (double) fortressRegionSize);
                int fortressMaxZ = (int) floor((bastion.z + 320) / (double) fortressRegionSize);
                for(int fx = fortressMinX; fx <= fortressMaxX; fx++)
                {
                    for (int fz = fortressMinZ; fz <= fortressMaxZ; fz++)
                    {
                        Pos fortress;
                        if(!getStructurePos(Fortress, MC_1_16_1, seed, fx, fz, &fortress)) //skips any fortresses that arent deemed viable by cubiomes, once again AI told me to do this but i figured out how myself using the library
                        {
                            continue;
                        }
                        if(!isViableStructurePos(Fortress, &nether, fortress.x, fortress.z, 0))
                        {
                            continue;
                        }
                        double dx = (double) fortress.x - bastion.x;
                        double dz = (double) fortress.z - bastion.z;
                        double distance = sqrt(dx * dx + dz * dz);

                        if(distance <= 320){ //counts the number of bastion-fortress pairings
                            pairCount++;
                            printf("Nearby fortress at X: %d, Z: %d, Distance from bastion: %.1f blocks\n",
                                    fortress.x, fortress.z, distance);
                        }
                    }
                }
            }
        }
    }
    printf("\nTotal bastions within 500 blocks: %d\n", bastionCount); //displays results
    printf("Fortresses within 320 blocks of any bastion: %d\n", pairCount);
    printf("\n--- Seed Summary ---\n");
    if(pairCount > 0)
    {
        printf("Viable bastion and fortress found\n");
    }
    else{
        printf("Either a bastion or fortress was not close enough\n");
    }
}
