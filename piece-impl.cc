module piece;

Move::Move(int dy, int dx) : dy{dy}, dx{dx} {}

Move::Move(Direction dir) : dy{0}, dx{0} {
  if (dir == Direction::Up) {
    dy = -1;
  } else if (dir == Direction::Down) {
    dy = 1;
  } else if (dir == Direction::Left) {
    dx = -1;
  } else if (dir == Direction::Right) {
    dx = 1;
  }
}

Piece::Piece(PieceId id, PlayerId owner, PieceType type, int strength)
    : id{id}, owner{owner}, type{type}, strength{strength} {
  moveset.insert(Move{Direction::Up});
  moveset.insert(Move{Direction::Down});
  moveset.insert(Move{Direction::Left});
  moveset.insert(Move{Direction::Right});
}

PieceId Piece::getId() const { return id; }
PlayerId Piece::getOwner() const { return owner; }
PieceType Piece::getType() const { return type; }
int Piece::getStrength() const { return strength; }
const std::set<Move> &Piece::getMoveset() const { return moveset; }

void Piece::addMove(Move move) { moveset.insert(move); }
void Piece::removeMove(Move move) { moveset.erase(move); }

void Piece::polarize() {
  type = type == PieceType::Data ? PieceType::Virus : PieceType::Data;
}

char Piece::symbol() const {
  int idx = id.value % LINKS_PER_PLAYER; // 0 to 7
  char first = (owner.value == 1) ? 'a' : 'A';
  return first + idx;
}

bool Piece::isVisibleTo(PlayerId player) const {
  // return true if player is owner or has entry in map and false otherwise
  if (player == owner)
    return true;
  auto it = visibility.find(player);
  if (it == visibility.end())
    return false;
  return it->second;
}

void Piece::revealTo(PlayerId player) { visibility[player] = true; }
