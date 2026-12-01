module firewall;

Firewall::Firewall(PlayerId owner): owner{owner} {}

std::optional<PlayerId> Firewall::onEnter(Piece &entering) {
  // the owner's own links pass through unaffected
  if (entering.getOwner() == owner) return std::nullopt;
  // any opponent link is revealed to owner
  entering.revealTo(owner);
  // a virus is downloaded by its own owner
  if (entering.getType() == PieceType::Virus) return entering.getOwner();
  return std::nullopt;
}

DisplayEffectInfo Firewall::getDisplayInfo() const {
  return DisplayEffectInfo{DisplayEffectKind::Firewall, owner};
}
