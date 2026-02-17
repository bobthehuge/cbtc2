#ifndef M_ERR_H
#define M_ERR_H

#define HERE(fmt, ...)                                                         \
    "%s/%s:%d " #fmt, __FILE__, __func__, __LINE__, __VA_ARGS__

#define UNREACHABLE() (m_err(4, HERE("UNREACHABLE")))
#define TODO() (m_err(4, HERE("TODO")))

void m_log(const char *fmt, ...);

void m_err(int code, const char *fmt, ...);

#endif /* ! M_ERR_H */
