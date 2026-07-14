#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <chrono> //NOLINT (build/c++11)

class Sighting{
    private:
        int speed_;
        int brightness_;

    public:
        friend std::ostream& operator<<(std::ostream& os, const Sighting& data);
        Sighting() = default;
        ~Sighting() = default;
        Sighting(int speed, int brightness);
        Sighting(const Sighting& other);
        Sighting& operator=(const Sighting& other);
        int GetSignature()const;
        bool operator<(const Sighting& other) const;
};

class Timer{
    private:
        std::chrono::high_resolution_clock::time_point start;
    public:
        void Reset();
        double CurrentTime() const;
};

//Paramaterized sighting constructor
Sighting::Sighting(int speed, int brightness){
    speed_ = speed;
    brightness_ = brightness;
}

//Overloaded stream operator to format sightings
std::ostream& operator<<(std::ostream& os, const Sighting& data){
    os << data.speed_ << " " << data.brightness_;
    return os;
}

//Deep copy constructor
Sighting::Sighting(const Sighting& other){
    speed_ = other.speed_;
    brightness_ = other.brightness_;
}

//Copy assignment
Sighting& Sighting::operator=(const Sighting& other){
    if(this == &other) return *this;

    speed_ = other.speed_;
    brightness_ = other.brightness_;

    return *this;
}

//Calculate and return the signature of a sighting
int Sighting::GetSignature() const{
    double val = static_cast<double>(speed_) * brightness_ / 10;
    return static_cast<int>(std::ceil(val));
}

//Linear search to search through sightings
bool LinearSearch(const std::vector<Sighting>& sightings, int signature){
    for(size_t i =0; i < sightings.size(); i++){
        if(sightings.at(i).GetSignature() == signature){
            return true;
        }
    }
    return false;
}

//Binary search to search through sightings
bool BinarySearch(std::vector<Sighting>& sightings, int signature, int lower, int upper){
    //Base case
    if(upper < lower){
        return false;
    }
    //Mid recalculation
    int mid = lower + (upper - lower) / 2;
    //Check for match
    if(sightings.at(mid).GetSignature() == signature){
        return true;
    }
    //If signature is lower
    else if(sightings.at(mid).GetSignature() > signature){
        return BinarySearch(sightings, signature, lower, mid-1);
    }
    //If signature is higher
    else{
        return BinarySearch(sightings, signature, mid+1, upper);
    }
}

bool Sighting::operator<(const Sighting& other) const{
    if(GetSignature() == other.GetSignature()){
        return speed_ < other.speed_;
        
    }
    return GetSignature() < other.GetSignature();
}

//Timer functions
void Timer::Reset(){
    start = std::chrono::high_resolution_clock::now();
}

double Timer::CurrentTime() const{
    auto end = std::chrono::high_resolution_clock::now();
    double elapsed_us = std::chrono::duration<double, std::micro>(end - start).count();
    return elapsed_us;
}

int main(int argc, char* argv[]){
    if(argc != 4){
        std::cerr << "Usage: " << argv[0] << " <sighting_file.dat> <signature_file.dat> <result_file.dat>" << std::endl;
        return 1;
    }

    Timer ct;

    //Vectors containing sightings and signatures and already counted signatures
    std::vector<Sighting> sightings;
    std::vector<int> signatures;

    //Opening each file
    std::ifstream sighting_file(argv[1]);
    std::ifstream signature_file(argv[2]);
    std::ofstream result_file(argv[3]);

    if(!sighting_file.is_open()){
        std::cerr << "Error: cannot open file " << argv[1] << std::endl;
        return 1;
    }
    
    int inpSpeed;
    int inpBrightness;
    while(sighting_file >> inpSpeed >> inpBrightness){
        sightings.push_back(Sighting(inpSpeed, inpBrightness));
    }

    if(sightings.empty()){
        std::cerr << "Error: no sightings found in " << argv[1] << std::endl;
        return 1;
    }

    if(!signature_file.is_open()){
        std::cerr << "Error: cannot open file " << argv[2]<< std::endl;
        return 1;
    }
    
    int signature;
    while(signature_file >> signature){
        signatures.push_back(signature);
    }

    if(signatures.empty()){
        std::cerr << "Error: no signatures found in " << argv[2] << std::endl;
        return 1;
    }

    if(!result_file.is_open()){
        std::cerr << "Error: cannot open file " << argv[3]<< std::endl;
        return 1;
    }

    char inp;
    std::cout << "Choice of search method ([l]inear, [b]inary)?" << std::endl;

    std::cin >> inp;
    while(inp != 'l' && inp != 'b'){
        std::cerr << "Incorrect choice" << std::endl;
        std::cin >> inp;
    }
    ct.Reset();
    int count = 0;
    if(inp == 'l'){
        for(size_t i = 0; i < signatures.size(); i++){
            if(LinearSearch(sightings, signatures[i])){
                count++;
            }
        }
        std::cout << "CPU time: " << ct.CurrentTime() << " microseconds" << std::endl;
    }
    else if(inp == 'b'){
        std::sort(sightings.begin(), sightings.end());
        for(size_t i = 0; i < signatures.size(); i++){
            if(BinarySearch(sightings, signatures[i], 0, static_cast<int>(sightings.size()) - 1)){
                count++;
            }
        }
        std::cout << "CPU time: " << ct.CurrentTime() << " microseconds" << std::endl;
    }
    result_file << count << std::endl;


    
    return 0;
}