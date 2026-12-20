# 40 Ghosts

A small first-person survival horror game I made in Unreal Engine 5.8.

You spawn by a lake at night. Ghosts start rising out of the ground and coming for you. You have 3 minutes, and two ways to survive: kill 40 ghosts, or climb the hill and reach the golden sanctuary inside the castle. If your health runs out or the timer hits zero, you lose.

## Play it

[Download for Windows (3.5 GB)](https://drive.google.com/file/d/1Bu8H7T4OSZ7LkrLCtYxAi3PB6K73H9Jc/view?usp=sharing)

Windows only · unzip, then run ElectricDreamsSample.exe


## Why I made it

I'd been following an Unreal landscape course and ended up with a castle map I really liked, with plains, trees, a pond and a castle on a cliff. It felt like a waste to leave it as just scenery, so I turned it into a game. I mainly wanted to learn how enemy AI, game rules and UI actually connect in Unreal.

## What's in it

- Enemies that chase you using the Nav Mesh, rise out of the ground when they spawn, and throw glowing orbs at you
- A spawner that keeps up the pressure over time without flooding the map
- Two win conditions and two lose conditions, plus a restart flow
- A HUD with health, kill count, a countdown timer and a small minimap
- A title screen that fades in before the game starts
- A health component written in C++ and shared by the player and the enemies
- Night lighting with torches marking the path up to the castle
- Wind, footsteps, gunshots and a jumpscare scream when a ghost gets too close

Everything else is built in Blueprints.

## Things that went wrong (and how I fixed them)

- **My GPU kept crashing.** I kept everything lightweight: no shadows on the torches, simple materials, a cap on how many ghosts can be alive at once, and a minimap that's captured once at the start instead of every frame.
- **The player walked through the rocks on the hill** instead of climbing them. The rocks I'd added had no proper collision. Fixing the collision, smoothing the path and adding a few invisible walls near the cliff edge made the climb work.
- **The title screen only flashed for a split second** because the level loaded straight away. I changed it to wait until the fade-out finishes.

## Controls

- WASD to move, mouse to look
- Left click to shoot
- Space to jump

## Built with

Unreal Engine 5.8, Blueprints, C++

## Credits

- "Whisper" creature model by Leks (Fab, free)
- Sound effects from Pixabay
- Landscape built following the Unreal Sensei course
