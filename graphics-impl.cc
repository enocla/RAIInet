module graphics;
import xwindow;
import board;
import square;
import squareeffect;
import piece;

import <string>;
import <iostream>;

using namespace std;

GraphicsDisplay::GraphicsDisplay(const Game &game,
                                 std::optional<PlayerId> viewpoint)
    : View{game, viewpoint},
      w{WINDOW_WIDTH, WINDOW_HEIGHT,
        viewpoint == PlayerId{2} ? 2 * 10 + WINDOW_WIDTH : 10, 10},
      drawn{Board::height,
            std::vector<Cell>(Board::width, Cell{'\0', -1, std::nullopt})} {}

void GraphicsDisplay::render() {
  PlayerId viewer = viewpoint ? *viewpoint : game.currentPlayer;

  for (int row = 0; row < Board::height; ++row)
    for (int col = 0; col < Board::width; ++col) {
      Cell now = cellAt(Position{row, col}, viewer);
      if (drawn[row][col] != now) {
        drawCell(Position{row, col}, now);
        drawn[row][col] = now;
      }
    }
  drawLines(playerLines(PlayerId{1}, viewer), 0, 0, BOARD_WIDTH_PX,
            BOARD_Y_START);
  drawLines(playerLines(PlayerId{2}, viewer), 0,
            BOARD_Y_START + BOARD_HEIGHT_PX, BOARD_WIDTH_PX, BOARD_Y_START);

  std::vector<std::string> panel{"Player " + to_string(viewer.value) +
                                 "'s abilities:"};
  for (const auto &line : abilityLines(viewer))
    panel.push_back(line);

  panel.push_back("");

  panel.push_back("Player " + std::to_string(game.currentPlayer.value) + "'s" +
                  " turn");

  panel.push_back("");

  panel.push_back(game.isOver()
                      ? "Player " + std::to_string(game.winner.value().value) +
                            " has won!"
                      : "");

  drawLines(panel, BOARD_WIDTH_PX, 0, PANEL_WIDTH_PX, WINDOW_HEIGHT);
  w.fillRectangle(BOARD_WIDTH_PX, 0, 1, WINDOW_HEIGHT, Xwindow::Black);
}

void GraphicsDisplay::drawLines(const std::vector<std::string> &lines, int x,
                                int y, int width, int height) {
  w.fillRectangle(x, y, width, height, Xwindow::White);
  int baseline = y + LINE_PADDING;
  for (const auto &line : lines) {
    baseline += LINE_HEIGHT_PX;
    w.drawString(x + LINE_PADDING, baseline, line);
  }
}

GraphicsDisplay::Cell GraphicsDisplay::cellAt(Position pos,
                                              PlayerId viewer) const {
  const Square &square = game.board.at(pos);
  Cell cell{' ',
            ((pos.row + pos.col) % 2) == 0 ? Xwindow::White : Xwindow::OffWhite,
            std::nullopt};

  if (square.effect) {
    DisplayEffectInfo info = square.effect->getDisplayInfo();
    switch (info.kind) {
    case DisplayEffectKind::ServerPort:
      cell.symbol = 'S';
      cell.colour = Xwindow::Blue;
      break;
    case DisplayEffectKind::Firewall:
      cell.symbol = info.owner == PlayerId{1} ? 'm' : 'w';
      cell.colour =
          info.owner == PlayerId{1} ? Xwindow::Orange : Xwindow::Magenta;
      break;
    case DisplayEffectKind::Blockade:
      cell.symbol = '_';
      cell.colour = Xwindow::Brown;
      break;
    }
  }

  if (square.occupant) {
    const Piece &piece = game.board.getPiece(*square.occupant);
    int colour = Xwindow::Black; // unknown to the viewer
    if (piece.isVisibleTo(viewer))
      colour =
          piece.getType() == PieceType::Data ? Xwindow::Green : Xwindow::Red;
    cell.link = Link{piece.symbol(), colour};
  }
  return cell;
}

void GraphicsDisplay::drawCell(Position pos, Cell cell) {

  int x = pos.col * CELL_SIZE_PX;
  int y = BOARD_Y_START + pos.row * CELL_SIZE_PX;

  int textX = x + CELL_SIZE_PX / 2 - 3;
  int textY = y + CELL_SIZE_PX / 2 + 4;

  w.rectangleWithBorders(x, y, CELL_SIZE_PX, CELL_SIZE_PX, cell.colour,
                         Xwindow::Black, 1);

  if (cell.link) {
    int size = CELL_SIZE_PX - 2 * LINK_INSET_PX;
    w.drawBorder(x + LINK_INSET_PX, y + LINK_INSET_PX, size, size,
                 cell.link->colour, 4);
    w.drawString(textX, textY, string{cell.link->symbol});
  } else if (cell.symbol != ' ') {
    w.drawString(textX, textY, string{cell.symbol});
  }
}
