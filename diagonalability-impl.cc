module diagonalability;
import board;
import piece;

DiagonalAbility::DiagonalAbility(PlayerId owner) : Ability{owner, "Diagonal"} {}

void DiagonalAbility::apply(Board &board, Player &user, const Target &target) {
  // target must be one of your links on the board
  Piece &link = ownLink(board, target);
  link.addMove(Move{Direction::UpLeft});
  link.addMove(Move{Direction::UpRight});
  link.addMove(Move{Direction::DownLeft});
  link.addMove(Move{Direction::DownRight});
}
