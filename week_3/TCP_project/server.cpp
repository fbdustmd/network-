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

    cout << "반환된 ip 주소 : " << text ;

    cout << "\n"<< "\n" <<"포트 번호 : "<< ep.port()<<"\n\n";

    asio::ip::tcp::acceptor receiver(context);

    asio::ip::tcp protocol = asio::ip::tcp::v4();

    bool state  = receiver.is_open();

    cout << "소켓 생성 전 : "<< state;

    receiver.open(protocol);

    state  = receiver.is_open();

    cout << "\n"<< "\n"<< "소켓 생성 후 : "<< state;
    
    boost::system::error_code ec;

    receiver.bind(ep,ec);

    if (ec)
    {
        std::cout << "\n\n" << ec.message();
        return 1;
    }
    else
    {
        std::cout << "\n\n" << "성공";
    }

    asio::ip::tcp::endpoint actual_address = receiver.local_endpoint();

    cout << "\n\n" << "실제로 할당된 ip : " << actual_address.address().to_string();

    cout << "\n\n" << "실제로 할당된 포트 : " << actual_address.port();

    receiver.listen(5,ec);

     if (ec)
    {
        std::cout << "\n\n" << ec.message();
        return 1;
    }
    else
    {
        std::cout << "\n\n" << "성공, 연결 대기중";
    }

    asio::ip::tcp::socket connection(context);

    cout << "\n\n" << "연결 대기중입니다.";

    receiver.accept(connection, ec);

    if (ec)
    {
        std::cout << "\n\n" << ec.message();
        return 1;
    }
    else
    {
        std::cout << "\n\n" << "성공, 연결 완료";
    }

    asio::ip::tcp::endpoint local = connection.remote_endpoint();

    cout << "\n\n" << "클라이언트의 ip : " << local.address();

    cout << "\n\n" << "클라이언트의 포트 : " << local.port();

    std::cin.get();
} 