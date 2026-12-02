export module graphics;

import <optional>;
import <string>;
import <vector>;

import ids;
import game;
import board;
import view;
import target;
import xwindow;

export class GraphicsDisplay : public View {
  static const int CELL_SIZE_PX = 50;

  static const int LINE_HEIGHT_PX = 20;
  static const int LINE_PADDING = 5;
  static const int LINES_RESERVE_TOP = 5;

  // player 1 info lines above the board
  static const int BOARD_Y_START =
      LINES_RESERVE_TOP * (LINE_HEIGHT_PX + LINE_PADDING);

  // board in the middle
  static const int BOARD_WIDTH_PX = Board::width * CELL_SIZE_PX;
  static const int BOARD_HEIGHT_PX = Board::height * CELL_SIZE_PX;

  // the current player's abilities
  static const int PANEL_WIDTH_PX = 200;

  static const int WINDOW_WIDTH = BOARD_WIDTH_PX + PANEL_WIDTH_PX;
  static const int WINDOW_HEIGHT = 2 * BOARD_Y_START + BOARD_HEIGHT_PX;

  // made in the constructor, player 2's window opens to the right of player 1's
  Xwindow w;

  static const int LINK_INSET_PX = CELL_SIZE_PX / 8;

  struct Link {
    char symbol;
    int colour; // black if unknown, else green/red
    bool operator==(const Link &) const = default;
  };

  struct Cell {
    char symbol;
    int colour;
    std::optional<Link> link;
    bool operator==(const Cell &) const = default;
  };

  std::vector<std::vector<Cell>> drawn;

  Cell cellAt(Position pos, PlayerId viewer) const;
  void drawCell(Position pos, Cell cell);
  void drawLines(const std::vector<std::string> &lines, int x, int y, int width,
                 int height);

public:
  explicit GraphicsDisplay(const Game &game,
                           std::optional<PlayerId> viewpoint = std::nullopt);
  void render() override;
};
