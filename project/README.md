# SeedFinder - Minecraft Seed Analyser for speedrunning

#### Video Demo:(https://youtu.be/t4Auv1hWdX4)

### Introduction

SeedFinder is a command-line application written in C that analyses Minecraft seeds to identify potentially good seeds for speedrunning. It works in Minecraft 1.16.1 specifically and uses the Cubiomes library to locate structures and biomes that the user might find useful.

## Context

This project needs a bit of background knowledge because it's probably somewhat of a niche topic for the CS50x final project. I have played a lot of Minecraft and, specifically, I have really been enjoying speedrunning. This is basically how quickly someone can beat the game, meaning from the moment you spawn into a world until you beat the final boss and run the credits. To speedrun Minecraft, you need items from structures - things like villages or shipwrecks that contain loot. For a successful/viable speedrun, you need to load into a world (also known as a "seed") that has the necessary structures, as some seeds might have nothing at all. The structures also have to be near the spawnpoint where you start, otherwise you'll be running for ages and it won't exactly be a "speed"run. Furthermore, there are multiple dimensions in the game that you need to travel to. The second dimension is the only other important ones where you'll need a seed to have "bastions" nearby, and a "Fortress" that's also near the bastion.

The most important structures, as commonly accepted by the speedrunning community, are villages, shipwrecks, ruined portals, and desert temples. The necessary nether structures are the bastion and the fortress, so these are the things the code will look for. I couldn't have it look for specific loot because Minecraft's chest generation happens only once a player interacts with it so there's no way to read the code for it. I did also include a biome analysis function - in complete honesty this project was originally going to look at biomes and determine if a seed would be cool to build a survival world around, but I pivoted to speedrunning because I just like it more and thought it would be much more of a challenge to code. I kept the biome analysis anyway though because I thought it was nice to have and can still benefit speedrunners, as the biome will reveal things like the availability of wood and ways to enter the nether.

This project relies on Cubiomes, which is an open-source C library developed by Cubitect. World generation is super complex and implementing the entire generation system would have been impossible for me. Cubiomes provides a lot of the core functions I'd need to develop my own code. I used AI to help me integrate Cubiomes into my codespace, understand some of its functions, and deal with debugging issues I encountered. I wrote and tested the program myself, did as much of the problem-solving and decision-making myself as I could, and did my best to get answers through the cubiomes library or online research before asking AI at all, to make sure I understand the functionality of my work and show that it is indeed a passion project on top of coursework. I have commented in my code all the points at which I had to refer to AI assistance.

## Functionality

This code will start by asking the user to enter a seed (typically just a code made of numbers, but can realistically be any alphanumeric combination. However, my code only accepts those numerical seeds to avoid confusion). It will then take the seed and, using Cubiomes, generate it to see what the map looks like. It will estimate the user's spawn position, check all the biomes near the spawnpoint, find the nearest of each type of structure, and calculate the straight line distance to them (the distance a player will have to run). After this, in the nether, the code will look for all bastions, and then from those bastions it will search in a 320 block area for a fortress, as bastions and fortresses have to come in pairs for a speedrun. It will then show the number of pairs it could find. I will explain this all in more detail below.

### Biome Analysis

The first stage of the program is the biome analysis - the code will identify the different biomes within a 1000 by 1000 block area around the world origin. The program loops through the x and z axis of the world by 100 block intervals, resulting in 121 unique locations being noted. It uses Cubiomes' list of unique IDs for each biome, which is a number in place of a name for the biome. If the ID has not already been recorded, the count goes up by one, but if it has already been recorded, it stays the same. The first one always goes up by one, so we can ensure we are only looking at unique biomes. These IDs are all stored into an array. The code then displays the count value to show how many unique biomes there are, and translates the IDs in the array through Cubiomes so that it can print the names of the biomes in English for the user.

### Overworld Structure Analysis

Next, the code looks for four different structures within 500 blocks of the estimated spawn location. It first figures out what the spawn location is and then does a 500 block search on the x and z axes, looking for villages, shipwrecks, desert temples, and ruined portals. Cubiomes actually just has a function that lets you look for these structures' configurations within the Minecraft seed, so that's what is being used. After finding one of these structures, it uses Pythagoras to determine the straight line distance from the player's spawnpoint. If multiple of the same structure is found, I've made it so that the code only chooses to display the closer one, because you'll never need to go to two of the same structure realistically. The code will print the coordinates, distance, and total number found of each structure type.

### Nether Structure Analysis

The nether contains bastions and fortresses, and for speedruns it's important that a world has both visible. The code determines the player's nether spawn by dividing the overworld spawn by 8. Admittedly, this isn't the best, but I'll explain in the design decisions section why I had to do the nether the way I decided to do it. The division by 8 is just because in Minecraft, distance in the nether is 8x that in the overworld, so to equalise it you have to divide by 8.

After determining the player's spawn through this method, the code then searches for bastions within a 500 block radius of this estimated location. For every qualifying bastion, the code then also searches a 320 block radius for a fortress. After doing this, the program prints a summary letting the user know whether there are viable bastion-fortress pairs, which is the last part of the speedrun that really needs scouting for.

## Files and Functions

### main.c

Starting point and backbone of the code - it initialises the Overworld generation, asks the user for the seed, estimates the spawn location and calls the other functions.

## countBiomes()

Uses nested loops to check coordinates at 100 block intervals. An integer array stores the IDs of all the unique biomes it can find to prevent duplicates.

## analyseBiomes()

Uses a boolean array to keep track of the biome IDs and convert them into readable biome names that can be displayed for the user.

## findStructure()

Locates overworld structures and obtains their configurations from Cubiomes. This lets you calculate the region boundaries and check potential structure locations to calculate their distance from spawn more accurately. It also makes sure only the closest of each type of structure is being accounted for.

## findNetherStructures()

Creates a separate generator but for the nether. It estimates the player's entry coordinates and searches for nearby bastions and fortresses.

### cubiomes/

This is the directory containing Cubiomes. The Cubiomes github repository, which I have linked, contains all the relevant information regarding how to use it and why it works the way it does. It includes important notes such as the fact that every time I searched and "found" a structure, I also had to check for the viability of the structure using getStructurePos() followed by isViableStructurePos(), just because the way Minecraft chooses to generate structures is pretty inefficient. I was already somewhat aware of Cubiomes' existence through hearing about some friends using it, but I had to search it up myself to make this project possible. The functions it provides are essential to generating and fetching information from a Minecraft seed.

## Design Decisions

Some important design decisions include:

- The biome analysis was part of my original idea for this project, which was just going to be seeing if a world would be good for building pretty things by checking which biomes were available at spawn. But I realised this was a lot more simple than I wanted it to be, so I switched to speedrunning. I kept the biome analysis anyway, because I figured it wouldn't hurt to have and can still benefit the speedrunner by getting an idea of the terrain they will be entering.
- I decided to limit the structure searches to 500 blocks any direction from spawn because anything more would be extremely slow for speedrunning.
- One of the biggest and best decisions I made was changing the findStructure function. With the help of AI, I learnt that you can actually edit this function to create a single reusable function for locating every overworld structure instead of having to create a findVillage, findShipwreck etc function and repeat the code four times. This cut down the length of the code and time taken to creat it immensely.
- To calculate the distance between two locations the code uses Pythagoras' theorem. It calculates the difference in the X and Y coordinates, squares them, and takes the root of their sum. I had to learn about the floor() function from the C mathematics library to make sure that the negative coordinates could be calculated properly too.
- I chose 1.16.1 specifically because it's easily the best and most popular MC version for speedrunning.
- The reason the bastion-fortress pair idea exists is because the player will have been displaced from their starting point by the time they have to go to the fortress. So it isn't helpful knowing "the fortress is 200 blocks east of spawn" if you've already travelled 50 blocks south to go to the bastion (because bastions always come before the fortress). The player might also choose to go to a different bastion depending on the bastion type. To account for all this, I decided to locate ALL possible bastions near the spawn. Then, for each located bastion, the code also searches 320 blocks FROM the bastion to the closest fortress. This creates a bastion-fortress pair, perfect for speedrunning and taking into account the displacement of the player by the time they have to go to the fortress.
- One issue is that the nether entry point will never be consistent. While it's true that the nether coordinates are divided by 8 from the overworld coordinates (going from (80, 160) to (120, 200) in the overworld is same as going from (10, 20) to (15, 25) in the nether), players could enter anywhere in the overworld depending on where they could find an entry. Since it's impossible to account for this, I had to assume that the nether entry would be the player's spawnpoint divided by 8, since they wouldn't have time to run too far from this point in the overworld anyway.

## Compilation and Usage

When you run the program you need to include the CS50 library, the Cubiomes library, and the standard C mathematics library, so the command looks like this:

gcc main.c cubiomes/libcubiomes.a -lcs50 -lm -o main

You then run the program by typing:

./main

This will ask the user to enter a seed and, once you enter a seed, the program will begin its analysis and display results in the terminal.

## Limitations

- The program does not search for buried treasures which are arguably the fastest seeds because you can't check chests in Minecraft without being in the game, so I saw it as redundant.
- I dicussed the issue with the nether entry in the design decisions section, it is arguably the biggest flaw in this program but there is genuinely nothing that can be done about it as far as I'm aware.
- The distances calculated by the program are straight-line, because it's impossible to account for elevation or obstacles that might require you to deviate from the fastest path.
- I originally wanted to make the program decide for you whether a seed was good or not, and potentially provide the routing. However, structure locations were, at best, predictions based on the Cubiomes viability checks, so it was not really enough to create solid pathing. Even if I wanted to use it that way, I think making the code decide on a path was beyond my skill level and may have to be something I revisit in the future.

## Acknowledgements

I used the Cubiomes library developed by Cubitect to access Minecraft world generation functions.

Cubiomes GitHub repository:
https://github.com/Cubitect/cubiomes

I used ChatGPT to help me integrate cubiomes into my codespace, understand difficult debugging issues, explore implementation approaches, and understand how to use the Cubiomes library if I encountered something that was not covered by CS50x. The project idea, objectives, decision-making, code, and documentation are all my own. Any AI assistance I made sure to comment on in the code itself.
