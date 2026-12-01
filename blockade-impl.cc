module blockade;

// nothing can enter a blockade square
bool Blockade::blocking(const Piece &) const {
  return true;
}

// never reached but required due to abstract SquareEffect base class
std::optional<PlayerId> Blockade::onEnter(Piece &) {
  return std::nullopt;
}

DisplayEffectInfo Blockade::getDisplayInfo() const {
  return DisplayEffectInfo{DisplayEffectKind::Blockade, std::nullopt};
}
