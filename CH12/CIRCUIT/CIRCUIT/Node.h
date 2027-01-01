#ifndef NODE_H
#define NODE_H

class Node {
public:
  
  void setGrounded() {
    m_grounded=true;
  }

  bool isGrounded() const  {
    return m_grounded;
  }
  
private:

  bool m_grounded{false};
  
};

#endif
