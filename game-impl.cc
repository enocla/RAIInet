module game;

Game::Game(GameSetup setup)
    : players{Player{PlayerId{1}}, Player{PlayerId{2}}},
      board{std::move(setup.links1), std::move(setup.links2)} {
  abilities = std::move(setup.abilities);
}

// player ids are 1-indexed
Player &Game::player(PlayerId id) { return players.at(id.value - 1); }
const Player &Game::player(PlayerId id) const {
  return players.at(id.value - 1);
}

void Game::download(PieceId pieceId, PlayerId recipient) {
  player(recipient).recordDownload(board.removeFromBoard(pieceId, recipient));
}

bool Game::handleBattle(Piece &opponent, Piece &challenger) {
  opponent.revealTo(challenger.getOwner());
  challenger.revealTo(opponent.getOwner());

  if (opponent.getStrength() > challenger.getStrength()) {
    // Opponent wins
    download(challenger.getId(), opponent.getOwner());
    return false;
  } else {
    // You win (you're stronger or tie)
    download(opponent.getId(), challenger.getOwner());
    return true;
  }
}

bool Game::move(PieceId pieceId, Direction dir) {
  if (isOver())
    return false;

  auto optionalpos = board.findPiece(pieceId);

  if (!optionalpos.has_value())
    return false;

  auto pos = optionalpos.value();
  auto &piece = board.getPiece(pieceId);

  if (piece.getOwner() != currentPlayer)
    return false;

  auto step = piece.moveFor(dir);
  if (!step.has_value())
    return false;
  auto next = Position{pos.row + step->dy, pos.col + step->dx};

  if (!board.inBoundsLeftRight(next))
    return false;

  bool offTop = next.row < 0;
  bool offBottom = next.row >= Board::height;
  if (offTop || offBottom) {
    bool opponentsEdge = piece.getOwner() == PlayerId{1} ? offBottom : offTop;
    if (!opponentsEdge)
      return false;
    download(piece.getId(), piece.getOwner());
    endTurn();
    return true;
  }

  auto &nextsquare = board.at(next);

  if (nextsquare.effect && nextsquare.effect->blocking(piece))
    return false;

  // Both pieces of the same player
  if (nextsquare.occupant.has_value() &&
      board.getPiece(nextsquare.occupant.value()).getOwner() ==
          piece.getOwner())
    return false;

  enter(piece, next);
  endTurn();
  return true;
}

bool Game::useAbility(int n, Target target) {
  if (isOver() || abilityUsedThisTurn)
    return false;

  auto &cards = abilities.at(currentPlayer.value - 1);

  if (n < 1 || n > (int)cards.size())
    return false;

  if (!cards[n - 1]->use(board, player(currentPlayer), target))
    return false;

  abilityUsedThisTurn = true;
  checkWin();
  notifyObservers();
  return true;
}

void Game::enter(Piece &piece, Position next) {
  auto &nextsquare = board.at(next);

  // squareEffect is called
  if (nextsquare.effect) {
    if (auto enterResult = nextsquare.effect->onEnter(piece);
        enterResult.has_value()) {
      download(piece.getId(), enterResult.value());
      return; // Nothing can happen after if something is downloaded
    }
  }

  if (nextsquare.occupant.has_value()) {
    auto &opponent = board.getPiece(nextsquare.occupant.value());
    // Battle
    if (!handleBattle(opponent, piece))
      return;
  }

  board.relocate(piece.getId(), next);
}

void Game::endTurn() {
  checkWin();
  currentPlayer = currentPlayer == PlayerId{1} ? PlayerId{2} : PlayerId{1};
  abilityUsedThisTurn = false;
  notifyObservers();
}

void Game::checkWin() {
  for (auto &p : players) {
    if (p.getDownloadedData() >= 4) {
      winner = p.getId();
      return;
    }
  }
  auto pred = [](const Player &p) { return p.getDownloadedViruses() < 4; };

  auto it = std::ranges::find_if(players, pred);

  if (it != players.end() && std::ranges::find_if(std::next(it), players.end(),
                                                  pred) == players.end()) {
    winner = it->getId();
  }
}

bool Game::isOver() const { return winner.has_value(); }
