#ifndef MOVENODE_H
#define MOVENODE_H

#include <vector>
#include "chess-library-master/include/chess.hpp"

using namespace chess;

class MoveNode {
 public:
  /* ===== CONSTRUCTORS ===== */
  
 MoveNode(Move m) : m_(m) {}
 MoveNode(Move m, std::vector<Move> c) : m_(m), children_(c) {}
  ~MoveNode(){}

  /* ===== GETTERS/SETTERS ===== */
  Move& getMove() {return m_;}
  std::vector<Move>& getChildren() {return children_;}

  void setMove(Move m) {m_ = m;}
  void addChild(Move m) {children_.push_back(m);}
 private:
  Move m_;
  std::vector<Move> children_;
}; 

#endif
