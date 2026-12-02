module downloadability;
import board;
import piece;

DownloadAbility::DownloadAbility(PlayerId owner) : Ability{owner, "Download"} {}

void DownloadAbility::apply(Board &board, Player &user, const Target &target) {
  // target must be owned by opponent
  const Piece &link = opponentLink(board, target);
  // take it off the board and count it as user's download
  user.recordDownload(board.removeFromBoard(link.getId(), user.getId()));
}
