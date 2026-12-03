# A* Map Planning and RViz Simulation

A ROS 2 (Python) package that generates a random 2D occupancy grid, plans a path across it with the **A\*** algorithm, and visualizes the grid, obstacles, start, goal, and resulting path in **RViz2**.

![RViz simulation](Map.png)

*Blue sphere = start, green sphere = goal, red cubes = obstacles, cyan line = planned path.*

---

## Table of Contents

- [Features](#features)
- [Repository Structure](#repository-structure)
- [Requirements](#requirements)
- [Installation](#installation)
- [Running the Simulation](#running-the-simulation)
- [RViz Setup](#rviz-setup)
- [Configuration](#configuration)
- [How It Works](#how-it-works)
- [ROS 2 Interface](#ros-2-interface)
- [Known Limitations](#known-limitations)
- [Possible Improvements](#possible-improvements)
- [Author](#author)

---

## Features

- Randomly generated occupancy grid (new map on every run)
- A\* path planning with a Euclidean-distance heuristic on a 4-connected grid
- Publishes the map, path, start, goal, and obstacles as standard ROS 2 messages
- Broadcasts a TF frame so everything is anchored in the `map` frame
- One-command launch of both the planner node and RViz2

---

## Repository Structure

```
.
├── Map.png                      # Screenshot of the RViz output
└── map_planning/                # ROS 2 package (ament_python)
    ├── package.xml              # Package manifest
    ├── setup.py                 # Build config, entry point, launch file install
    ├── setup.cfg
    ├── resource/map_planning    # ament resource index marker
    ├── launch/
    │   └── map_launch.py        # Launches the planner node + RViz2
    ├── map_planning/
    │   ├── __init__.py
    │   └── plan.py              # Main node: grid, A*, publishers
    └── test/                    # Standard ament lint tests (copyright, flake8, pep257)
```

---

## Requirements

- Ubuntu with a ROS 2 distribution installed (the repo was developed with Python 3.12, which corresponds to Ubuntu 24.04 / ROS 2 Jazzy)
- ROS 2 packages: `rclpy`, `geometry_msgs`, `nav_msgs`, `std_msgs`, `visualization_msgs`, `tf2_ros`, `rviz2`, `launch`, `launch_ros`
- Python: `numpy`

Install NumPy if it isn't already available:

```bash
sudo apt install python3-numpy
```

---

## Installation

```bash
# 1. Create a workspace (skip if you already have one)
mkdir -p ~/ros2_ws/src
cd ~/ros2_ws/src

# 2. Clone the repository
git clone https://github.com/Marwan-Aly37/A-Star-Map-planning-and-RVIZ-simulation.git

# 3. Build the package
cd ~/ros2_ws
colcon build --packages-select map_planning

# 4. Source the workspace
source install/setup.bash
```

---

## Running the Simulation

**Option 1: launch file (planner + RViz2 together)**

```bash
ros2 launch map_planning map_launch.py
```

**Option 2: run the planner alone**

```bash
ros2 run map_planning plan
```

Then start RViz2 separately in another terminal:

```bash
rviz2
```

When the node starts it logs either `Path Found` or `No path found`.

---

## RViz Setup

RViz2 opens with a default configuration, so you need to add the displays once. Set **Fixed Frame** to `map`, then add:

| Display type | Topic          | Shows                   |
|--------------|----------------|-------------------------|
| Map          | `/grid`        | The occupancy grid      |
| Path         | `/path`        | The A\* path as poses   |
| MarkerArray  | `/markerWall`  | Obstacles (red cubes)   |
| Marker       | `/markerStart` | Start point (blue)      |
| Marker       | `/markerGoal`  | Goal point (green)      |
| Marker       | `/markerPath`  | Path line (cyan)        |

Tip: save your configuration (`File → Save Config As`) so you don't have to repeat this each time.

---

## Configuration

All parameters are set in the `Map.__init__` method in `map_planning/map_planning/plan.py`:

| Variable            | Default  | Description                                                                 |
|---------------------|----------|-----------------------------------------------------------------------------|
| `gridWidth`         | `10`     | Number of cells along x                                                     |
| `gridHeight`        | `10`     | Number of cells along y                                                     |
| `resolution`        | `0.5`    | Size of one cell in meters                                                  |
| `obstacleThreshold` | `50`     | A cell is an obstacle if its value is **greater than** this                 |
| `start`             | `(0, 0)` | Start cell `(x, y)`                                                         |
| `goal`              | `(5, 5)` | Goal cell `(x, y)`                                                          |
| `neighbours`        | 4 moves  | Allowed moves: up, down, left, right                                        |

The obstacle density is controlled in `createGrid()` by `np.random.randint(0, 80, ...)`. Cell values are drawn from 0–79, and any value above the threshold (50) is an obstacle, which makes roughly a third of cells obstacles. Lower the upper bound (or raise the threshold) for fewer obstacles.

After editing, rebuild:

```bash
cd ~/ros2_ws && colcon build --packages-select map_planning && source install/setup.bash
```

---

## How It Works

All logic lives in a single node class, `Map` (in `plan.py`), which extends `rclpy.node.Node`.

### 1. Grid generation (`createGrid`)

Creates a `gridWidth × gridHeight` NumPy array of random integers in `[0, 80)`. Each value is treated as an occupancy "probability": values above `obstacleThreshold` are obstacles.

### 2. A\* search (`astar`)

- **Open set:** a priority queue (`heapq`) of `(f_cost, (x, y))` entries, initialised with the start cell.
- **Cost so far (`g_cost`):** a dictionary mapping each visited cell to its cheapest known cost from the start. Each step costs `1`.
- **Heuristic (`distance`):** Euclidean distance from a cell to the goal. This never overestimates the true cost on a 4-connected grid, so the heuristic is admissible and the path found is optimal.
- **Expansion:** pop the lowest-`f` cell. For each of its four neighbours, skip it if it is out of bounds or an obstacle; otherwise, if this route to it is cheaper than any known one, update `g_cost`, record the parent in `follow`, and push it with `f = g + h`.
- **Path reconstruction:** when the goal is popped, follow the `follow` parent links back to the start and reverse the list. The result is published as a `Path` message and logged as `Path Found`.
- If the queue empties without reaching the goal, the node logs `No path found`.

### 3. Visualization

- **Obstacles** are collected into `self.walls` as the search discovers them (`astar` appends any blocked neighbour it examines), then drawn as red cubes.
- A **timer** runs every `0.5 s` and republishes the start marker, goal marker, wall markers, path line, and the TF transform.
- The grid (`OccupancyGrid`) and the path (`Path`) are published **once**, at the end of node start-up.

### 4. Coordinate conversion

Grid indices are converted to world coordinates (meters) by multiplying by `resolution`:

```
world_x = grid_x * resolution
world_y = grid_y * resolution
```

---

## ROS 2 Interface

### Published topics

| Topic          | Type                                   | Rate / timing | Description                    |
|----------------|----------------------------------------|---------------|--------------------------------|
| `/grid`        | `nav_msgs/OccupancyGrid`               | Once          | The generated map              |
| `/path`        | `nav_msgs/Path`                        | Once          | Planned path (as poses)        |
| `/markerStart` | `visualization_msgs/Marker`            | 2 Hz          | Start sphere                   |
| `/markerGoal`  | `visualization_msgs/Marker`            | 2 Hz          | Goal sphere                    |
| `/markerWall`  | `visualization_msgs/MarkerArray`       | 2 Hz          | Obstacle cubes                 |
| `/markerPath`  | `visualization_msgs/Marker`            | 2 Hz          | Path as a `LINE_STRIP`         |

### Transforms

| Parent | Child           | Notes                                       |
|--------|-----------------|---------------------------------------------|
| `map`  | `planner_frame` | Static offset of `(1.0, 1.0, 0.0)`, 2 Hz    |

### Entry point

`plan = map_planning.plan:main` (run with `ros2 run map_planning plan`).

---

## Known Limitations

- **No guarantee a path exists.** The map is random, so some runs will print `No path found`. Just rerun.
- **Start and goal are not checked for obstacles.** If either lands on an obstacle cell, the result can be misleading (the start is always expanded, and the goal can never be entered if blocked).
- **Only discovered obstacles are drawn.** Cells that A\* never examined are not added to the wall list, so some obstacles on the grid may not appear as cubes. The `/grid` topic shows the full map.
- **Static setup.** Start, goal, and map size are hard-coded rather than ROS parameters, and the map does not change after launch.
- **Grid published once.** If RViz starts after the node, the `/grid` and `/path` messages may be missed (they use the default volatile QoS). The markers are republished every 0.5 s so they always appear.
- `package.xml` only declares `rclpy` as a dependency, and the description and license fields are still `TODO`.

---

## Possible Improvements

- Expose grid size, start, goal, and obstacle density as ROS 2 parameters
- Allow 8-connected (diagonal) movement with a matching heuristic
- Let the user pick start and goal with RViz's *2D Pose Estimate* / *2D Goal Pose* tools
- Use transient-local QoS for `/grid` and `/path` so late subscribers still receive them
- Guarantee valid start and goal cells, and animate the search (open/closed sets)
- Add the missing dependencies, description, and license to `package.xml`

---

## Author

**Marwan Aly**: [@Marwan-Aly37](https://github.com/Marwan-Aly37)
