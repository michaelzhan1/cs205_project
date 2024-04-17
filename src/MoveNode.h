#ifndef MOVENODE_H
#define MOVENODE_H

#include <vector>
#include <limits>
#include "chess-library-master/include/chess.hpp"

using namespace chess;

class MoveNode {
 public:
  /* ===== CONSTRUCTORS ===== */
  MoveNode() :
    _score(std::numeric_limits<double>::quiet_NaN())
  {};

  MoveNode(Move m) :
    _m(m), _score(std::numeric_limits<double>::quiet_NaN())
  {}
  
  MoveNode(Move m, std::vector<MoveNode> c) :
    _m(m), _children(c), _score(std::numeric_limits<double>::quiet_NaN())
  {}

  ~MoveNode()
  {}
  
  /* ===== GETTERS/SETTERS ===== */
  Move& getMove() {return _m;}
  std::vector<MoveNode>& getChildren() {return _children;}
  double getScore() {return _score;}
  
  void setMove(Move m) {_m = m;}
  void addChild(MoveNode m) {_children.push_back(m);}
  void setScore(double score) {_score = score;}
  
 private:
  Move _m;
  std::vector<MoveNode> _children;
  double _score;
}; 

#endif
