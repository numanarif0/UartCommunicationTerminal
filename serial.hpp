#include <string>
#include <vector>
#include <cstdint>



using namespace std;

class Serial{

    public: 
        Serial();
        ~Serial();

        bool open(const string& portname,unsigned int baud_rate);
        void close();
        bool isOpen();
        int read(uint8_t* buffer, unsigned int bytesToRead);
        int write(const uint8_t* data, unsigned int length);

        int write(const string& text); 
        int write(const vector<uint8_t>& data );

    private:

        void* hPort;
        bool connected;







};