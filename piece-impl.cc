module piece;

Move::Move(int dy, int dx) : dy{dy}, dx{dx} {}

Move::Move(Direction dir) : dy{0}, dx{0} {
  if (dir == Direction::Up || dir == Direction::UpLeft ||
      dir == Direction::UpRight)
    dy = -1;
  if (dir == Direction::Down || dir == Direction::DownLeft ||
      dir == Direction::DownRight)
    dy = 1;
  if (dir == Direction::Left || dir == Direction::UpLeft ||
      dir == Direction::DownLeft)
    dx = -1;
  if (dir == Direction::Right || dir == Direction::UpRight ||
      dir == Direction::DownRight)
    dx = 1;
}

int sign(int v) {
  if (v > 0)
    return 1;
  if (v < 0)
    return -1;
  return 0;
}

Move Move::unit() const { return Move{sign(dy), sign(dx)}; }

Piece::Piece(PieceId id, PlayerId owner, PieceType type, int strength)
    : id{id}, owner{owner}, type{type}, strength{strength} {
  moveset.insert(Move{Direction::Up});
  moveset.insert(Move{Direction::Down});
  moveset.insert(Move{Direction::Left});
  moveset.insert(Move{Direction::Right});
}

Piece::~Piece() {}

PieceId Piece::getId() const { return id; }
PlayerId Piece::getOwner() const { return owner; }
PieceType Piece::getType() const { return type; }
int Piece::getStrength() const { return strength; }
const std::set<Move> &Piece::getMoveset() const { return moveset; }

std::optional<Move> Piece::moveFor(Direction dir) const {
  for (Move m : moveset) {
    if (m.unit() == Move{dir})
      return m;
  }
  return std::nullopt;
}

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
