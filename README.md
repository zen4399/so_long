# so_long

This is a 42 so_long project implementation.

- Language: C
- Graphics: MiniLibX
- Libft: included via submodule folder libft
- Build: Makefile (targets: all, clean, fclean, re, bonus)

How to build:
- make
- make bonus

How to run:
- ./so_long maps/valid_map.ber

Mandatory
- Parse .ber map (rectangular, enclosed by walls, allowed characters 0/1/C/E/P, counts: 1 P, 1 E, >=1 C)
- Verify reachability (DFS) from P to all C and E
- Render with MiniLibX, move with WASD or arrows, block walls
- Print movement count each move on the shell
- ESC or close button exits cleanly

Bonus (bonus build only: make bonus)
- Enemy patrols (tile 'M'), touching them causes game over
- On-screen HUD for move count
- Simple sprite animation for player (toggles between textures if textures/player2.xpm exists)
- Loop hook used to update enemies and animation

Assets
- textures/*.xpm are expected. Optional for bonus:
  - textures/enemy.xpm
  - textures/player2.xpm
If optional textures are missing, the game still runs; enemy image and additional player frame will be skipped.

Notes
- Error output format: "Error\n" followed by a message to stderr
- See docs/EXPLANATION.md and docs/REVIEW_QA.md for details
- UML diagrams: docs/UML.md
