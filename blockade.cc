export module blockade;

import <optional>;
import piece;
import squareeffect;

export class Blockade : public SquareEffect {
public:
  bool blocking(const Piece &entering) const override; // returns true
  DisplayEffectInfo getDisplayInfo() const override;
};
