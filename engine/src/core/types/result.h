#pragma once
#include "error.h"
//#include <new> // IWYU pragma: keep
#include <expected>

namespace vm {
    template<typename t_val>
    using result = std::expected<t_val, error>;

    using err = std::unexpected<error>;

/*
    template <typename t_val>
    class [[nodiscard("don't ignore results!")]] result {
    public:
        result(::std::nullptr_t) {}

        static auto ok(t_val&& val) {
            result<t_val> res(nullptr);
            new(&res.m_val) t_val(::std::move(val));
            res.m_has_value = true;
            return res;
        }

        static auto err(error&& err_val) {
            result<t_val> res(nullptr);
            res.m_has_value = false;
            new(&res.m_err) error(::std::move(err_val));
            return res;
        }
        
        ~result() {
            if (m_has_value) {
                m_val.~t_val();
            }
            else {
                m_err.~error();
            }
        }

        result(const result&) = delete;
        result& operator=(const result&) = delete;

        result(result&& other) noexcept : m_has_value(other.m_has_value) {
            if (m_has_value) {
                new(&this->m_val) t_val(::std::move(other.m_val));
            }
            else {
                new(&this->m_err) error(::std::move(other.m_err));
            }
        }

        result& operator=(result&& other) noexcept {
            if (this == &other) {
                return *this;
            }

            if (m_has_value && other.m_has_value) {
                m_val = ::std::move(other.m_val);
            } 
            else if(!m_has_value && !other.m_has_value) {
                m_err = ::std::move(other.m_err);
            }
            else if(m_has_value && !other.m_has_value) {
                m_val.~t_val();
                m_has_value = other.m_has_value;
                new(&m_err) error(::std::move(other.m_err));
            }
            else {
                m_err.~error();
                m_has_value = true;
                new(&m_val) t_val(::std::move(other.m_val));
            }
            return *this;
        }

        explicit operator bool() const noexcept {
            return m_has_value;
        }

        bool operator!() const noexcept {
            return !m_has_value;
        }

        t_val& operator*() & noexcept {
            return m_val;
        }

        const t_val& operator*() const& noexcept {
            return m_val;
        }

        t_val&& operator*() && noexcept {
            return ::std::move(m_val);
        }

        const t_val&& operator*() const&& noexcept {
            return ::std::move(m_val);
        }

        error& get_error() & noexcept {
            return m_err;
        }

        const error& get_error() const& noexcept {
            return m_err;
        }

        error&& get_error() && noexcept {
            return ::std::move(m_err);
        }

    private:
        bool m_has_value;
        union {
            t_val m_val;
            error m_err;
        };
    };
*/
}
