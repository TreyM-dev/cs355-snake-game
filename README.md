# Snake Game — CS 355 Final Project

A classic Snake game built as the final project for CS 355.

## Team

| Name | GitHub |
|------|--------|
| Trey Moses | [@TreyM-dev](https://github.com/TreyM-dev) |
| Manolo Bermeo | [@manolobermeoo](https://github.com/manolobermeoo) |

## About

Snake is a game where the player steers a growing snake around a bounded grid,
eating food to grow longer while avoiding collisions with the walls and with the
snake's own body. The game ends when the snake collides with itself or a wall.

## Planned Features

- [ ] Grid-based game board with rendering loop
- [ ] Snake movement with arrow-key / WASD input
- [ ] Food spawning at random open positions
- [ ] Growth on eating food
- [ ] Collision detection (walls and self)
- [ ] Score tracking and high score
- [ ] Game over screen and restart
- [ ] Start menu

## Getting Started

_To be filled in once the tech stack is set up._

## Project Structure

```
.
├── README.md
└── .gitignore
```

## Team Workflow

So that the commit history clearly shows both partners' contributions:

1. **Pull before you start working:**
   ```
   git pull origin main
   ```
2. **Make small, focused commits** with clear messages describing what changed:
   ```
   git add .
   git commit -m "Add collision detection for walls"
   ```
3. **Push your work so the other person can see it:**
   ```
   git push origin main
   ```

Commit early and often — a steady history from both of us is better than a few
large commits.

## Generating the Commit Log for Submission

To produce a readable commit log for turn-in:

```
git log --pretty=format:"%h | %an | %ad | %s" --date=short > commit-log.txt
```

To see a summary of commits per author:

```
git shortlog -s -n
```
