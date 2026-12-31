#ifndef CONNECTION_H
#define CONNECTION_H
#include <cstddef>
class Component;

template <typename T>
class Connection {

public:
  // Constructor:
  Connection(const T * component, size_t terminal);

  // Accessor:
  const T * getComponent() const;

  // Accessor:
  size_t getTerminal() const;

  // Equality:
  bool operator==(const Connection<T> & right) const;
  
private:

  const T         *m_component;
  const size_t     m_terminal;
};

#include "Connection.icc"

#endif
