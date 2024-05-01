#ifndef MOVENODE_H
#define MOVENODE_H

#include <vector>
#include "chess-library-master/include/chess.hpp"

using namespace chess;

class MoveNode {
  public:
    /* ===== BEGIN CONSTRUCTORS ===== */

    /**
     * Default constructor
     * @return MoveNode
    */
    MoveNode() {}

    /**
     * Constructor from a chess move object
     * @param Move m
     * @return MoveNode
    */
    MoveNode(Move m) : _m(m) {}

    /**
     * Destructor
     * @return void
    */
    ~MoveNode() {}

    /* ===== END CONSTRUCTORS ===== */
    
    /* ===== GETTERS/SETTERS ===== */

    /**
     * Move getter
     * @return Move&, a reference to the move object
    */
    Move& getMove() {return _m;}

    /**
     * Children getter
     * @return std::vector<MoveNode>&, a reference to the vector of children
    */
    std::vector<MoveNode>& getChildren() {return _children;}
    
    /**
     * Move setter
     * @param Move m
     * @return void
    */
    void setMove(Move m) {_m = m;}

    /**
     * Add a child to the vector of children
     * @param MoveNode m
     * @return void
    */
    void addChild(MoveNode m) {_children.push_back(m);}

    /* ===== END GETTERS/SETTERS ===== */
  
  private:
    Move _m;
    std::vector<MoveNode> _children;
};//Class MoveNode

#endif