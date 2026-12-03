export module swapability;

import <vector>;
import <random>;
import <stdexcept>;
import ids;
import board;
import player;
import ability;
import piece;
import square;

// swaps one of your links with a random other link on the board
export class SwapAbility : public Ability {
  void apply(Board &, Player &user, const Target &) override;

public:
  explicit SwapAbility(PlayerId owner);
};

SwapAbility::SwapAbility(PlayerId owner) : Ability{owner, "Swap"} {}

// seed from which link is on which square
unsigned boardSeed(const Board &board) {
  unsigned seed = 0;
  for (int row = 0; row < Board::height; ++row)
    for (int col = 0; col < Board::width; ++col) {
      const Square &square = board.at(Position{row, col});
      seed = seed * 31 + (square.occupant ? square.occupant->value + 1 : 0);
    }
  return seed;
}

void SwapAbility::apply(Board &board, Player &user, const Target &target) {
  // target must be owned by you
  PieceId id = ownLink(board, target).getId();

  std::vector<PieceId> others;
  for (int i = 0; i < PLAYER_COUNT * LINKS_PER_PLAYER; ++i)
    if (i != id.value && board.findPiece(PieceId{i}))
      others.push_back(PieceId{i});
  if (others.empty())
    throw std::invalid_argument{"no other link to swap with"};

  std::default_random_engine rng{boardSeed(board)};
  board.swapPositions(id, others[rng() % others.size()]);
}
