# CS31-Final-Project

**Project Specifications:**
At each turn the player may take one of these actions:

- Move one step up, down, left, or right to an empty position (i.e., one not occupied by a Flatulan). If the player attempts to move into the wall of the city (e.g., down, when on the bottom row) or to a position occupied by a Flatulan, the player does not move.
- Preach to the Flatulans adjacent to the player orthogonally or diagonally (i.e., to any Flatulans next to the player in the eight directions). Each of those Flatulans independently has a 2/3 probability of the player converting that Flatulan to no longer pollute the air. A Flatulan who has been converted should be removed from the game, since it poses no further threat to the player and is thus irrelevant.
- The game allows the user to select the player's action by typing u/d/l/r for moving or just hitting enter for preaching. The user may also type q to prematurely quit the game.

When it's the Flatulans' turn, each Flatulan picks a random direction (up, down, left, or right) with equal probability. The Flatulan moves one step in that direction if it can; however, if doing so would cause the Flatulan to move into a wall of the city (e.g., down, when on the bottom row) or to the position occupied by the player, it does not move. More than one Flatulan may occupy the same position; in that case, instead of F, the display will show a digit character indicating the number of Flatulans at that position (where 9 indicates 9 or more). After each Flatulan attempts to move (even if it doesn't actually move), if it is now orthogonally adjacent to the player (i.e., next to the player directly above, below, to the left, or to the right, but not diagonally), the player suffers one blast of gas from that Flatulan. If this is the tenth gas blast the player has suffered during the game, the player passes out and the game is over.

Game:
- To create a Game, you specify a number of rows and columns and the number of Flatulans to start with. The Game object creates an appropriately sized City and populates it with the Player and the Flatulans.
- A game may be played. (Notice that the city is displayed after the Flatulans have had their turn to move, but not after the player has had its turn.)

City:
- When a City object of a particular size is created, it has no Flatulans or player. In the City coordinate system, row 1, column 1 is the upper-left-most position that can be occupied by a Flatulan or Player. (If a City were created with 7 rows and 8 columns, then the lower-right-most position that could be occupied would be row 7, column 8.)
- You may tell a City object to create or destroy a Flatulan at a particular position.
- You may tell a City object to create a Player at a particular position.
- You may tell a City object to have all the Flatulans in it make their move.
- You may tell a City object that the Flatulans around the player are being preached to. Flatulans that are converted must be removed from the City, since they serve no further purpose in the game.
- You may ask a City object if the player is at a particular position.
- You may ask a City object its size, how many Flatulans are at a particular position, and how many Flatulans altogether are in the City.
- You may ask a City object whether moving from a particular position in a particular direction would not go outside the bounds of the City, and if it wouldn't, what the resulting position would be.
- You may ask a City object for access to its player.
- A City object may be displayed on the screen, showing the locations of the Flatulans and player, along with other status information.

Player:
- A Player is created at some position (using the City coordinate system, where row 1, column 1 is the upper-left-most position, etc.).
- You may tell a Player to move in a particular direction or to preach.
- You may tell a Player it has suffered a gas blast.
- You may ask a Player for its position, age (i.e., how many turns the player has survived without passing out), and health status (i.e., how many more gas blasts the player's suffering will cause the player to pass out).

Flatulan:
- A Flatulan is created at some position (using the City coordinate system, where row 1, column 1 is the upper-left-most position, etc.).
- You may tell a Flatulan to move.
- You may ask a Flatulan object for its position.

**Skills:**
C++

*Note: No AI was used in any capacity for this project. 
