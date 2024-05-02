#ifndef MOVENODE_H
#define MOVENODE_H

#include <vector>
#include "chess-library-master/include/chess.hpp"

using namespace chess;

/**
 * Class MoveNode
 * Represents a node in the tree of possible moves
*/
class MoveNode {
  public:
    /* ===== CONSTRUCTORS ===== */
    /**
     * Default constructor
     * @return a MoveNode object
    */
    MoveNode() {}

    /**
     * Constructor from a chess move object
     * @param m a chess move object
     * @return a MoveNode object
    */
    MoveNode(Move m) : _m(m) {}

    /**
     * Destructor
    */
    ~MoveNode() {}
    /* ===== END CONSTRUCTORS ===== */


    /* ===== GETTERS/SETTERS ===== */
    /**
     * Move getter
     * @return a reference to the move object
    */
    Move& getMove() {return _m;}

    /**
     * Children getter
     * @return a reference to the vector of children
    */
    std::vector<MoveNode>& getChildren() {return _children;}
    
    /**
     * Move setter
     * @param m a move object
    */
    void setMove(Move m) {_m = m;}

    /**
     * Add a child to the vector of children
     * @param mn a MoveNode object
    */
    void addChild(MoveNode mn) {_children.push_back(mn);}
    /* ===== END GETTERS/SETTERS ===== */
  
  private:
    /* ===== PRIVATE ATTRIBUTES ===== */
    Move _m;                          // the associated move
    std::vector<MoveNode> _children;  // a vector of children of this node
    /* ===== END PRIVATE ATTRIBUTES ===== */

};//Class MoveNode

#endif