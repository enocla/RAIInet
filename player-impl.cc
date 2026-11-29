module player;

Player::Player(PlayerId id) : id{id} {}

PlayerId Player::getId() const { return id; }
int Player::getDownloadedData() const { return downloadedData; }
int Player::getDownloadedViruses() const { return downloadedViruses; }

void Player::recordDownload(PieceType type) {
  if (type == PieceType::Data) {
    downloadedData++;
  } else {
    downloadedViruses++;
  }
}
