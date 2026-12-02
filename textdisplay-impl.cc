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
  for (int row = 0; row < game.board.height; ++row) {
    for (int col = 0; col < game.board.width; ++col) {
      // get square, check occupant, check square effect
      const Square &square = game.board.at(Position{row, col});
      if (square.occupant) {
        const Piece &piece = game.board.getPiece(*square.occupant);
        std::cout << piece.symbol();
      } else if (square.effect) {
        DisplayEffectInfo info = square.effect->getDisplayInfo();
        switch (info.kind) {
        case DisplayEffectKind::ServerPort:
          std::cout << 'S';
          break;
        case DisplayEffectKind::Firewall:
          std::cout << (info.owner == PlayerId{1} ? 'm' : 'w');
          break;
        case DisplayEffectKind::Blockade:
          std::cout << '_'; // decided to use underscore fn (can change later)
          break;
        }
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
  PlayerId viewer = viewpoint ? *viewpoint : game.currentPlayer;
  printPlayer(PlayerId{1}, viewer);
  printBoard();
  printPlayer(PlayerId{2}, viewer);
}

// list the viewer's cards with their numbers and used/unused
void TextDisplay::showAbilities() {
  PlayerId viewer = viewpoint ? *viewpoint : game.currentPlayer;
  for (const auto &line : abilityLines(viewer))
    std::cout << line << '\n';
}
