#ifndef MOVENODE_H
#define MOVENODE_H

#include <vector>
#include "chess-library-master/include/chess.hpp"

using namespace chess;

class MoveNode {
  public:
    /* ===== CONSTRUCTORS ===== */
    MoveNode() {};

    MoveNode(Move m) :
      _m(m)
    {};
    
    MoveNode(Move m, std::vector<MoveNode> c) :
      _m(m), _children(c)
    {}

    ~MoveNode()
    {}
    
    /* ===== GETTERS/SETTERS ===== */
    Move& getMove() {return _m;}
    std::vector<MoveNode>& getChildren() {return _children;}
    
    void setMove(Move m) {_m = m;}
    void addChild(MoveNode m) {_children.push_back(m);}
  
  private:
    Move _m;
    std::vector<MoveNode> _children;
}; 

#endif
