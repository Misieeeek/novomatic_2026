module;

module AutoLayout.Edge;

namespace autol {
Edge::Edge(int fromID, int toID) : fromID_(fromID), toID_(toID) {}

int Edge::getFromID() const { return fromID_; }

int Edge::getToID() const { return toID_; }
}  // namespace autol
