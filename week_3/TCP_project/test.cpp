#include <iostream>
#include <boost/asio.hpp>
#include <boost/version.hpp>

int main()
{
    boost::asio::io_context io;

    std::cout << "Boost Version: " << BOOST_LIB_VERSION << "\n";
    std::cout << "Boost.Asio Test Success\n";

    return 0;
}