module blockade;

// nothing can enter a blockade square
bool Blockade::blocking(const Piece &) const {
  return true;
}

DisplayEffectInfo Blockade::getDisplayInfo() const {
  return DisplayEffectInfo{DisplayEffectKind::Blockade, std::nullopt};
}
