# UML Diagrams

This document provides UML-style diagrams (Mermaid) to visualize control flow and interactions among major functions in the so_long project. It covers:
- Program initialization and main loop
- Map parsing and validation
- Rendering pipeline and HUD/animation
- Enemy system (Bonus)
- Input handling and movement
- Game over and restart (Bonus)

Note: Some nodes or branches are compiled only for Bonus builds (-DBONUS).

## 1) Program Initialization and Main Loop

```mermaid
flowchart TD
    A[main(argc, argv)] -->|args check| B[init_game]
    B --> C[mlx_init]
    C --> D[parse_map]
    D --> E[load_all_images]
    E --> F[mlx_new_window]
    F --> G[render_map]
    G -->|hooks| H[mlx_key_hook(handle_key)]
    H --> I[mlx_hook(Close, close_window)]
    I --> J{BONUS?}
    J -->|yes| K[mlx_loop_hook(tick)]
    J -->|no| L[skip]
    K --> M[mlx_loop]
    L --> M[mlx_loop]
```

## 2) Map Parsing and Validation

```mermaid
flowchart TD
    A[parse_map(path, &map)] --> B[init_map]
    B --> C[read file lines]
    C --> D[measure width/height]
    D --> E[allocate grid]
    E --> F[for each row: check_and_fill_row]
    F --> G[check_boundaries]
    G --> H[validate counts (1 P, 1 E, >=1 C)]
    H --> I[is_path_valid]
    I --> J[alloc_bool_grid]
    J --> K[dfs from player_pos]
    K --> L[check_unreachable]
    L --> M{OK?}
    M -->|no| X[error_exit]
    M -->|yes| N[return]
```

### 2.1) check_and_fill_row

```mermaid
flowchart TD
    A[check_and_fill_row(m, y, line)]
    A --> B[for x in 0..width-1]
    B --> C{char = line[x]}
    C -->|P| D[set player_pos; cnt_player++]
    C -->|E| E[cnt_exit++]
    C -->|C| F[cnt_col++]
    C -->|other| G{is_valid_tile_char?}
    G -->|no| X[error_exit("Invalid char")]
    G -->|yes| H[write to grid[y][x]]
    H --> B
```

### 2.2) Reachability (is_path_valid)

```mermaid
sequenceDiagram
    participant Map as t_map
    participant Valid as is_path_valid
    participant Vis as alloc_bool_grid
    participant DFS as dfs
    participant Check as check_unreachable

    Valid->>Vis: alloc_bool_grid(h, w)
    Valid->>DFS: dfs(m, vis, player_y, player_x)
    DFS-->>Valid: marks reachable cells
    Valid->>Check: check_unreachable(m, vis)
    Check-->>Valid: true/false
    Valid-->>Map: return ok
```

## 3) Rendering Pipeline (render_map) and HUD/Animation

```mermaid
flowchart TD
    A[render_map(g)] --> B[for y in 0..height-1]
    B --> C[for x in 0..width-1]
    C --> D[put_image_by_char(g, grid[y][x], x, y)]
    D --> C
    C --> E{BONUS?}
    E -->|yes| F[draw_enemies]
    F --> G[draw_hud (move count)]
    E -->|no| H[skip]
```

```mermaid
flowchart TD
    A[put_image_by_char]
    A --> B{tile == PLAYER?}
    B -->|yes| C{BONUS && player_frame && img_player2?}
    C -->|yes| D[mlx_put img_player2]
    C -->|no| E[mlx_put img_player]
    B -->|no| F[choose by tile: wall/space/exit/collectible]
```

## 4) Tick Loop (Bonus) and Enemy Interaction

```mermaid
sequenceDiagram
    participant Loop as tick
    participant Enemy as move_enemies
    participant Coll as check_enemy_collision
    participant GO as show_game_over
    participant Render as render_map

    Loop->>Enemy: move_enemies(g) [if not game_over/won]
    Enemy-->>Loop: updated enemy positions
    Loop->>Coll: check_enemy_collision(g)
    alt collision
        Coll-->>Loop: true
        Loop->>GO: show_game_over(g)
    else no collision
        Coll-->>Loop: false
    end
    Loop->>Render: render_map(g)
```

### 4.1) move_enemies (random walk with constraints)

```mermaid
flowchart TD
    A[move_enemies] --> B[for each enemy]
    B --> C[move_counter++]
    C --> D{>= threshold?}
    D -->|no| B
    D -->|yes| E[rand dir (up/down/left/right)]
    E --> F[new_x,new_y]
    F --> G{inside bounds and not WALL?}
    G -->|yes| H[enemy.x/y = new]
    G -->|no| I[skip]
    H --> B
    I --> B
```

## 5) Input Handling and Movement

```mermaid
flowchart TD
    A[handle_key] --> B{BONUS && game_over?}
    B -->|yes| C{'R' -> restart_game; 'ESC' -> exit}
    B -->|no| D{key}
    D -->|ESC| E[exit]
    D -->|W/S/A/D or arrows| F[move_player(dx,dy)]
    F --> G[nx,ny = pos + delta]
    G --> H[next = grid[ny][nx]]
    H --> I{WALL?}
    I -->|yes| J[return]
    I -->|no| K{EXIT?}
    K -->|yes| L{collected == cnt_col?}
    L -->|yes| M[++move_count; print; win; exit]
    L -->|no| J[return]
    K -->|no| N{COLLECTIBLE?}
    N -->|yes| O[map.collected++]
    N -->|no| P[continue]
    O --> Q[update grid: old P->'0', new -> 'P']
    P --> Q
    Q --> R[++move_count; printf]
    R --> S[render_map]
```

## 6) Game Over and Restart (Bonus)

```mermaid
flowchart TD
    A[show_game_over] --> B[mlx_string_put messages]
    B --> C[await handle_key: 'R' or ESC]

    subgraph Restart
    D[restart_game] --> E[reset counts: collected, moves]
    E --> F[restore collectibles on map if needed]
    F --> G[free_enemies]
    G --> H[init_enemies]
    H --> I[game_over = 0]
    I --> J[render_map]
    end
```

## 7) Close/Exit Sequence

```mermaid
flowchart TD
    A[close_window] --> B{BONUS?}
    B -->|yes| C[free_enemies]
    B -->|no| D[skip]
    C --> E[destroy_images]
    D --> E[destroy_images]
    E --> F[mlx_destroy_window]
    F --> G[free_map]
    G --> H[exit]
```
