Q: How do you ensure the map is valid per the subject?
A: parse_map measures size, allocates the grid, and for each line check_and_fill_row validates characters and counts while filling. check_boundaries enforces walls around the map. is_path_valid runs DFS flood fill from the player to ensure all collectibles and the exit are reachable. Any violation triggers error_exit which prints "Error\n" followed by a message.

Q: How is the movement count displayed?
A: Mandatory: printed to the shell at each successful movement. Bonus: additionally drawn on screen via mlx_string_put in the HUD.

Q: How are enemies implemented?
A: In bonus builds, map character 'M' spawns enemies. init_enemies builds a linked list. move_enemies performs a random step every N frames, staying within bounds and not entering walls. draw_enemies renders them. check_enemy_collision compares with the player; collision sets game_over and shows game over text.

Q: How do you avoid breaking the mandatory part with bonus code?
A: The build adds the -DBONUS macro only for the bonus target. Code paths guarded by #ifdef BONUS keep mandatory behavior unaffected when using the default non-bonus build.

Q: What happens if bonus textures are missing?
A: Enemy and the second player frame textures are loaded via an optional loader that returns NULL on failure. Rendering checks for NULL and skips those draws. The game still runs without crashing.

Q: How is memory managed?
A: The map grid is freed in free_map. All images are destroyed in destroy_images. Enemy lists are freed via free_enemies at exit and on restart. MLX window is destroyed on close. There are no allocations without corresponding frees.

Q: What is the complexity of the path validation?
A: O(W*H) for the DFS flood fill plus a linear scan to verify reachability of C/E, which is also O(W*H).

Q: Why DFS over BFS?
A: DFS with an explicit visited grid is simple and sufficient for reachability in a grid without weighted edges. BFS would be similar complexity; shortest path is not required by the subject.

Q: Are there safeguards for invalid moves?
A: Movement checks the next tile; walls block movement. Exiting before collecting all collectibles is ignored. After a valid move, the player's previous tile becomes EMPTY, and the move count increments.

Q: How is the animation implemented?
A: A frame counter increments each tick; player_frame toggles periodically. Rendering uses player_frame to choose between player images if a second frame exists, giving a simple animation effect. If absent, it falls back to a single frame.

Q: How do you handle closing the window and ESC?
A: ESC exits immediately. Clicking the window close (DestroyNotify) triggers clean up of images, enemies (bonus), window, and map memory, then exits.
