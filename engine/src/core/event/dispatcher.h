#pragma once
#include "event.h"

namespace vm::ev {

class dispatcher {
public:
	dispatcher(event& event_) : m_event(event_) {}

	template<typename t_event, typename t_func>
	bool dispatch(t_func&& func) {
		if (t_event::is_same(m_event.type)) {
			m_event.handled |= func(static_cast<t_event&>(m_event));
			return true;
		}
		return false;
	}

private:
	event& m_event;
};

}