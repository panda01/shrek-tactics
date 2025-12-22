use Allegro for the actual graphics.

first build out a playable world flat landscape
first build out the loop without graphics engine.

Just playing around.


This build follows cmake so inorder to build 
```bash
mkdir -p build && cd build && cmake .. && make && ./shrek-tactics
```

## Current Functionality for Testing

### Build and Run
1. Execute the build command above from the project root directory
2. The program should compile without errors
3. A window titled "Shrek Tactics!" should appear with dimensions 2560x2000 pixels
4. The window should display a 15x15 grid of grass tiles (128x128 pixels each)
5. A soldier sprite should be visible at the top-left corner of the grid (position 0,0)

### Visual Elements
- **Grid**: 15x15 tiles of grass texture, offset 40px from the screen edges
- **Title**: "Shrek Tactics!" text in white at the top-left corner (0,0)
- **Soldier**: A man sprite at grid position (0,0)
- **Selection Highlight**: Yellow glowing border around the currently selected tile
  - Border consists of 4 layers with increasing opacity (50, 100, 150, 200)
  - Each layer is 4px thick with 4px spacing between layers
  - The glow effect should be visible with proper alpha blending
- **Menu Panel**: 500px wide panel on the right side of the grid with grey border
  - Appears when hovering over a tangible object
  - Shows darker background when inactive, lighter when active

### Mode 1: Selection Mode (Default)

**Purpose**: Navigate the world and select tiles

**Visual Indicators**:
- Menu is visible but has dark background (inactive state)
- Selection highlight (yellow glow) is visible on current tile
- No blue highlighted tiles

**Controls**:
- **Arrow Keys (Up/Down/Left/Right)**: Move the yellow selection highlight
  - Movement wraps around: pressing right at the rightmost tile moves to leftmost tile
  - Movement wraps around: pressing down at bottom moves to top
  - Movement wraps around: pressing left at leftmost tile moves to rightmost tile
  - Movement wraps around: pressing up at top moves to bottom
- **Enter Key**: 
  - When on an empty tile: Does nothing
  - When on soldier at (0,0): Activates the menu and enters Menu Mode

**Expected Behavior**:
1. Start at center of grid (position 7,7)
2. Use arrow keys to navigate to soldier at (0,0)
  - From center: Press Up 7 times, then Left 7 times
  - OR: Press Left 7 times (wraps to right side), then Up 7 times
3. Menu should appear on the right side showing "ACTIONS" with "Move" and "Exit" options
4. Menu background should be dark grey (inactive)
5. Press Enter to activate menu

### Mode 2: Menu Mode

**Purpose**: Select an action for the tangible object

**Visual Indicators**:
- Menu background is lighter grey (active state)
- "Move" option is highlighted in yellow (first option selected by default)
- Selection highlight (yellow glow) remains on the soldier's tile
- No blue highlighted tiles

**Controls**:
- **Up Arrow**: Move menu selection up (wraps to bottom)
- **Down Arrow**: Move menu selection down (wraps to top)
- **Enter Key**: Execute the selected menu option
  - "Move": Enters Move Mode
  - "Exit": Returns to Selection Mode
- **Left/Right Arrows**: Do nothing (only up/down work in menus)

**Expected Behavior**:
1. Menu opens with "Move" option highlighted in yellow
2. Press Down Arrow: "Exit" option becomes highlighted in yellow
3. Press Up Arrow: "Move" option becomes highlighted again
4. Press Enter on "Move": Enters Move Mode
5. Press Enter on "Exit": Returns to Selection Mode (menu becomes dark again)

### Mode 3: Move Mode

**Purpose**: Select a destination tile to move the tangible object

**Visual Indicators**:
- Menu remains visible with "Move" option highlighted (active state)
- Selection highlight (yellow glow) is visible and can be moved
- **Light blue transparent overlay** (20% opacity, RGB: 0,150,255) on all valid move destinations
- Valid move destinations are tiles within Manhattan distance based on move_speed
  - Soldier has move_speed = 3, so can move up to 3 tiles horizontally/vertically
  - Blue highlights appear in a diamond/plus pattern around the soldier

**Controls**:
- **Arrow Keys (Up/Down/Left/Right)**: Move the yellow selection highlight
  - Movement wraps around: pressing right at edge stops at edge
  - Movement wraps around: pressing down at bottom stops at bottom
  - Movement wraps around: pressing left at edge stops at edge
  - Movement wraps around: pressing up at top stops at top
- **Enter Key**:
  - On a blue-highlighted tile: Executes the move
    - Soldier sprite moves from source to destination
    - Selection highlight moves to new position
    - Returns to Selection Mode
    - Menu updates for new position
  - On a non-highlighted tile: Does nothing
- **Escape Key**: Cancels move mode and returns to Selection Mode

**Expected Behavior from Soldier at (0,0) with move_speed=3**:
1. After selecting "Move" from menu, blue highlights should appear on:
   - (1,0), (2,0), (3,0) - right 1-3 tiles
   - (0,1), (0,2), (0,3) - down 1-3 tiles
   - Combinations: (1,1), (1,2), (2,1) - diagonal paths with Manhattan distance ≤ 3
   - Total: ~12 tiles should be highlighted in light blue
2. Use arrow keys to navigate to a blue tile (e.g., (2,1))
3. Press Enter: Soldier moves to the selected position
4. Selection highlight remains on the new position
5. Mode returns to Selection Mode
6. Menu updates (soldier still has "Move" and "Exit" options)

**Alternative Test from (0,0)**:
1. Enter Move Mode
2. Press Escape: Returns to Selection Mode without moving
3. Menu becomes inactive (dark background)
4. Soldier remains at (0,0)

### Edge Case Testing

**Test 1: Wrapping Behavior**
- In Selection Mode: Navigate from (0,0) left → should go to (14,0)
- In Selection Mode: Navigate from (0,0) up → should go to (0,14)
- In Move Mode: Navigate from (0,0) left → should go to (14,0)
- In Move Mode: Navigate from (0,0) up → should go to (0,14)

**Test 2: Invalid Move Attempts**
- Enter Move Mode with soldier at (0,0)
- Navigate to a tile WITHOUT blue highlight (e.g., (5,5))
- Press Enter → Nothing should happen, soldier stays at (0,0)
- Press Escape → Returns to Selection Mode

**Test 3: Move Distance Calculation**
- From (0,0) with move_speed=3:
  - (3,0) should be highlighted (distance = 3)
  - (4,0) should NOT be highlighted (distance = 4)
  - (2,1) should be highlighted (distance = 2+1 = 3)
  - (2,2) should NOT be highlighted (distance = 2+2 = 4)
  - (1,2) should be highlighted (distance = 1+2 = 3)

**Test 4: Occupied Tile Blocking**
- Blue highlights should only appear on EMPTY tiles
- Currently, soldier at (0,0) is the only occupied tile
- If soldier moves to (2,0), then (2,0) should not be available for future moves
- Other soldiers would block movement

**Test 5: Collision Prevention**
- Attempting to add a second tangible to an occupied square fails
- This is tested programmatically: `world.add_tangible()` returns false

### Transparency Testing

**Alpha Blending Verification**:
1. Selection highlight yellow border should have gradient opacity effect
   - Inner layers more transparent, outer layers more opaque
2. Blue move highlights should be semi-transparent
   - You should clearly see the grass texture through the blue overlay
   - Blue should be approximately 20% opacity
3. If colors appear solid (not transparent), alpha blending is not working

### Exit the Program

- **Escape Key** (in Selection Mode): Closes the program
- **Close Window Button**: Closes the program
- **Escape Key** (in Move Mode): Cancels move, returns to Selection Mode (does NOT exit program)

### Expected File Structure
- Executable: `build/shrek_tactics`
- Assets: `assets/grass_small_2.png` (128x128), `assets/man_small.png`
- Fonts: `assets/fonts/Times_New_Roman.ttf`

### Performance Expectations
- Program should run at 30 FPS (timer set to 1/30 second)
- Navigation should be responsive with no lag
- No memory leaks (all allocated memory cleaned up on exit)