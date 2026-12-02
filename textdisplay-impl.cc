module textdisplay;

import <iostream>;
import <string>;
import board;
import square;
import piece;
import squareeffect;
import player;
import ability;

const std::string BOARD_BORDER = "========";

void TextDisplay::printPlayer(PlayerId player, PlayerId viewer) const {
  for (const auto &line : playerLines(player, viewer))
    std::cout << line << '\n';
}

void TextDisplay::printBoard() const {
  std::cout << BOARD_BORDER << '\n';
  // display board
  const Board &board = game.getBoard();
  for (int row = 0; row < Board::height; ++row) {
    for (int col = 0; col < Board::width; ++col) {
      // get square, check occupant, check square effect
      const Square &square = board.at(Position{row, col});
      if (square.occupant) {
        std::cout << square.occupant->symbol();
      } else if (square.effect) {
        std::cout << effectSymbol(square.effect->getDisplayInfo());
      } else {
        std::cout << '.';
      }
    }
    std::cout << '\n';
  }
  std::cout << BOARD_BORDER << '\n';
}

TextDisplay::TextDisplay(const Game &game, std::optional<PlayerId> viewpoint)
    : View{game, viewpoint} {}

void TextDisplay::render() {
  // viewer is current player if viewpoint is empty
  PlayerId viewer = currentViewer();
  // player 1 above the board, everyone else below
  printPlayer(PlayerId{1}, viewer);
  printBoard();
  for (int p = 2; p <= PLAYER_COUNT; ++p)
    printPlayer(PlayerId{p}, viewer);
}

// list the viewer's cards with their numbers and used/unused
void TextDisplay::showAbilities() {
  for (const auto &line : abilityLines(currentViewer()))
    std::cout << line << '\n';
}
