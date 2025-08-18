Architecture overview

- Core data structures
  - t_pos: integer position (x, y)
  - t_rect: rectangle for software rendering in graphics.c
  - t_map: grid (char**), width/height, counts of P/E/C, collected, player_pos
  - t_enemy: singly-linked list of enemies with position and a move_counter
  - t_game: MLX context, window, map, counters, images, runtime flags, enemy list

- Control flow
  1) main.c initializes MLX, parses the map, creates the window, loads images
  2) For Mandatory, rendering is invoked on start and after movements
  3) For Bonus, a loop hook (tick) runs every iteration:
     - Move enemies on a frame schedule
     - Detect enemy collision to trigger game over
     - Bump frame counter for simple animation
     - Render the scene and HUD
  4) Input is handled via mlx_key_hook in handle_key.c:
     - Movement: WASD/arrow keys
     - ESC exits
     - In game-over (bonus), R restarts, ESC exits

- Map parsing and validation
  - parse_map → measure_map_size → alloc_grid → check_and_fill_row → check_boundaries → is_path_valid
  - is_path_valid does DFS flood fill from player to mark reachable tiles
  - check_unreachable scans for any C/E not visited; otherwise path is valid
  - Error format is consistent via error_exit: writes "Error\n" then perror-like message to stderr

- Rendering
  - Tile rendering via textures loaded in load_images.c
  - put_image_by_char maps tile characters to their respective images
  - render_map iterates the grid and draws tiles; in bonus builds also draws enemies and HUD
  - graphics.c offers software raster routines (rectangle, borders) for potential fallback drawing

- Bonus features
  - Enemy patrols:
    - Map character 'M' is accepted in BONUS builds
    - init_enemies scans the grid for 'M' and builds a linked list
    - move_enemies randomly moves each enemy within boundaries avoiding walls
    - draw_enemies blits enemies using img_enemy if provided
    - check_enemy_collision compares enemy and player positions
    - restart_game resets counters, regenerates collectibles from empty spaces, re-initializes enemies
  - HUD:
    - draw_hud shows on-screen movement count via mlx_string_put
  - Sprite animation:
    - t_game has frame_counter and player_frame
    - tick increments frame_counter and render uses player_frame to switch between textures if img_player2 exists

- Memory and resources
  - All images are destroyed in destroy_images
  - Enemies are freed on exit and before re-initialization in restart_game
  - Map memory is freed in free_map
  - MLX window is destroyed on close; hooks ensure clean exit

- Design decisions
  - Optional asset loading for bonus textures to avoid hard dependency
  - BONUS macro separates mandatory from bonus behavior cleanly
  - Minimal changes to mandatory flow; loop hook is added only in bonus builds
  - Enemy tiles are not removed from map grid to keep map text intact; drawing overlays enemies independently

- Algorithms
  - DFS flood fill for reachability (O(W*H))
  - Enemy random walk with boundary/wall checks

- Edge cases
  - Map too small or non-rectangular
  - Duplicate or missing P/E, missing C
  - No valid path from P to E through all C
  - Player trying to exit before collecting all C
  - Graceful handling when optional bonus textures are missing
