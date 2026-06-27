#pragma once

#if __has_include(<mysql/jdbc.h>)
#include <mysql/jdbc.h>
#elif __has_include(<jdbc/mysql_driver.h>)
#include <jdbc/mysql_driver.h>
#include <jdbc/mysql_connection.h>
#include <jdbc/cppconn/connection.h>
#include <jdbc/cppconn/driver.h>
#include <jdbc/cppconn/exception.h>
#include <jdbc/cppconn/prepared_statement.h>
#include <jdbc/cppconn/resultset.h>
#include <jdbc/cppconn/statement.h>
#elif __has_include(<mysql/mysql_driver.h>)
#include <mysql/mysql_driver.h>
#include <mysql/mysql_connection.h>
#include <mysql/cppconn/connection.h>
#include <mysql/cppconn/driver.h>
#include <mysql/cppconn/exception.h>
#include <mysql/cppconn/prepared_statement.h>
#include <mysql/cppconn/resultset.h>
#include <mysql/cppconn/statement.h>
#elif __has_include(<mysql_driver.h>)
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <cppconn/connection.h>
#include <cppconn/driver.h>
#include <cppconn/exception.h>
#include <cppconn/prepared_statement.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#else
#error "MySQL Connector/C++ JDBC headers were not found. Set MYSQL_CONCPP_ROOT to a Connector/C++ root containing include/mysql/jdbc.h or legacy jdbc headers."
#endif
