module polarizeability;
import board;
import piece;

PolarizeAbility::PolarizeAbility(PlayerId owner) : Ability{owner, "Polarize"} {}

void PolarizeAbility::apply(Board &board, Player &user, const Target &target) {
  board.getPiece(linkOnBoard(board, target))
      .polarize(); // don't need ownership check (can polarize any link)
}
