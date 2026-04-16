module;

export module AutoLayout.Edge;

export namespace autol {
class Edge {
 public:
  Edge(int FromID, int toID);

  [[nodiscard]] int getFromID() const;
  [[nodiscard]] int getToID() const;

 private:
  int fromID_;
  int toID_;
};
}  // namespace autol
