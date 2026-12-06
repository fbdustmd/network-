#include <iostream>
#include <boost/asio.hpp>
#include <boost/version.hpp>

using namespace std;
namespace asio = boost::asio;

int main () {
    asio::io_context context;
    
    asio::ip::address ip = asio::ip::make_address("127.0.0.1"); 

    asio::ip::tcp::endpoint ep(ip, 8080);

    std::string text = ep.address().to_string();

    cout << "ip 주소 : " << text ;

    cout << "\n"<< "\n" <<"포트 번호 : "<< ep.port()<<"\n\n";

    asio::ip::tcp protocol = asio::ip::tcp::v4();

    asio::ip::tcp::socket client_socket(context);
    
    boost::system::error_code ec;

    client_socket.bind(ep,ec);

    if (ec)
    {
        std::cout << "\n\n" << ec.message();
        return 1;
    }
    else
    {
        std::cout << "\n\n" << "성공";
    }

    cout << "\n\n" << "연결 대기중입니다.";

    asio::ip::tcp::endpoint local = client_socket.local_endpoint();

    client_socket.connect(local, ec);

    return 0;
} 