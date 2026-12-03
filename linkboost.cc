export module linkboost;

import <set>;
import ids;
import board;
import player;
import ability;
import piece;

// every move of one of your links goes one more square in the same direction
export class LinkBoost : public Ability {
  void apply(Board &, Player &user, const Target &) override;

public:
  explicit LinkBoost(PlayerId owner);
};

LinkBoost::LinkBoost(PlayerId owner) : Ability{owner, "Link Boost"} {}

void LinkBoost::apply(Board &board, Player &user, const Target &target) {
  // target must be one of your links on the board
  Piece &link = ownLink(board, target);

  // every move goes one more square in the same direction
  auto moves = link.getMoveset();
  for (Move m : moves)
    link.removeMove(m);
  for (Move m : moves)
    link.addMove(Move{m.dy + m.unit().dy, m.dx + m.unit().dx});
}
