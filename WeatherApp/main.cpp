#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

struct Location {
    int id;
    string name;
    double latitude;
    double longitude;
    bool isFavorite;

    Location() : id(0), name(""), latitude(0.0), longitude(0.0), isFavorite(false) {}

    Location(int _id, string _name, double _latitude, double _longitude)
            : id(_id), name(_name), latitude(_latitude), longitude(_longitude), isFavorite(false) {}
};

class WeatherData {
public:
    virtual void displayTheData() = 0;
    virtual ~WeatherData() {}
};

class WeatherForecast : public WeatherData {
private:
    json hourlyData;
    json dailyData;

public:
    WeatherForecast() {}

    void displayTheData() override {
        cout << "\nWeather Forecast Data:\n";
        cout << "1. Hourly Weather Forecast\n";
        cout << "2. Daily Weather Forecast\n";
        cout << "Choose the Forecast Type: ";
        int choice;
        cin >> choice;
        /*switch (choice) {
            case 1:
                displayHourlyForecast();
                break;
            case 2:
                displayDailyForecast();
                break;
            default:
                cout << "Invalid choice.\n";
        }*/
    }

    void fetchWeatherData(double latitude, double longitude) {
        CURL *curl;
        CURLcode res;

        curl_global_init(CURL_GLOBAL_DEFAULT);
        curl = curl_easy_init();
        if (curl) {
            string url = "https://api.open-meteo.com/v1/forecast?latitude="+to_string(latitude)+"&longitude="+ to_string(longitude) +"1&hourly=temperature_2m,precipitation_probability,surface_pressure,cloud_cover,wind_speed_10m,is_day,direct_radiation,temperature_1000hPa,temperature_500hPa,temperature_100hPa&daily=sunrise,sunset,rain_sum&models=best_match";
            curl_easy_setopt(curl, CURLOPT_URL, url.c_str());

            string response_data;
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_data);

            res = curl_easy_perform(curl);

            if (res != CURLE_OK) {
                cerr << "curl_easy_perform() failed: " << curl_easy_strerror(res) << endl;
            } else {
                cout << "\nWeather Data retrieved successfully:\n";
               // cout << response_data << endl;

                // Parse the response data into JSON
                json weatherData = json::parse(response_data);
                /*hourlyData = weatherData["hourly"];
                dailyData = weatherData["daily"];*/

                displayHourlyWeather(response_data);


            }

            // Cleanup
            curl_easy_cleanup(curl);
        }
        curl_global_cleanup();
    }


    void fetchDailyWeatherData(double latitude, double longitude) {
        CURL *curl;
        CURLcode res;

        curl_global_init(CURL_GLOBAL_DEFAULT);
        curl = curl_easy_init();
        if (curl) {
            string url = "https://api.open-meteo.com/v1/forecast?latitude=51.5085&longitude=-0.1257&daily=sunrise,sunset,rain_sum";
            curl_easy_setopt(curl, CURLOPT_URL, url.c_str());

            string response_data;
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_data);

            res = curl_easy_perform(curl);

            if (res != CURLE_OK) {
                cerr << "curl_easy_perform() failed: " << curl_easy_strerror(res) << endl;
            } else {
                cout << "\nWeather Data retrieved successfully:\n";
                // cout << response_data << endl;

                // Parse the response data into JSON
                json weatherData = json::parse(response_data);
                /*hourlyData = weatherData["hourly"];
                dailyData = weatherData["daily"];*/


                displaydailyWeather(response_data);

            }

            // Cleanup
            curl_easy_cleanup(curl);
        }
        curl_global_cleanup();
    }


    // Function to export weather data to CSV format
    void exportToCSV(const json& data, const string& filename) {
        ofstream file(filename);
        if (file.is_open()) {
            file << data.dump();
            file.close();
            cout << "Data exported to CSV successfully.\n";
        } else {
            cerr << "Unable to open file: " << filename << endl;
        }
    }

    void exportToJSON(const json& data, const string& filename) {
        ofstream file(filename);
        if (file.is_open()) {
            file << data.dump(4); // Use pretty print with indentation of 4 spaces
            file.close();
            cout << "Data exported to JSON successfully.\n";
        } else {
            cerr << "Unable to open file: " << filename << endl;
        }
    }



    static size_t WriteCallback(void *contents, size_t size, size_t nmemb, string *data) {
        data->append((char *) contents, size * nmemb);
        return size * nmemb;
    }


    void displayHourlyWeather(string response_data) {
        json weatherData = json::parse(response_data);
        string time = weatherData ["hourly"]["time"][0];
        double temperature = weatherData ["hourly"]["temperature_2m"][0];
        double prescription = weatherData ["hourly"]["precipitation_probability"][0];
        double pressure = weatherData ["hourly"]["surface_pressure"][0];
        double cloudness = weatherData ["hourly"]["cloud_cover"][0];
        double wind = weatherData ["hourly"]["wind_speed_10m"][0];
        double is_day = weatherData ["hourly"]["is_day"][0];
        double radiation = weatherData ["hourly"]["cloud_cover"][0];
        double temprature_pressure_1000 = weatherData ["hourly"]["temperature_1000hPa"][0];
        double temprature_pressure_500 = weatherData ["hourly"]["temperature_500hPa"][0];
        double temprature_pressure_100 = weatherData ["hourly"]["temperature_100hPa"][0];

        std::cout << "time: " << time << "" << std::endl;
        std::cout << "Temperature: " << temperature << "C" << std::endl;
        std::cout << "prescription: " << prescription << "%" << std::endl;
        std::cout << "pressure: " << pressure << "hPa" << std::endl;
        std::cout << "cloudness: " << cloudness << "%" << std::endl;
        std::cout << "wind: " << wind << "km/h" << std::endl;
        std::cout << "is day:" << pressure << "" << std::endl;
        std::cout << "radiation: " << radiation << "W/m²" << std::endl;
        std::cout << "temperature pressure-1000hPa: " << pressure << "C" << std::endl;
        std::cout << "temperature pressure-500hPa: " << pressure << "C" << std::endl;
        std::cout << "temperature pressure-100hPa: " << pressure << "C" << std::endl;

    }

    void displaydailyWeather(string response_data) {
        json weatherData = json::parse(response_data);
        string time = weatherData ["daily"]["time"][0];
        string sunrise = weatherData ["daily"]["sunrise"][0];
        string sunset = weatherData ["daily"]["sunset"][0];
        double rainsum = weatherData ["daily"]["rain_sum"][0];
        std::cout << "time: " << time << "" << std::endl;
        std::cout << "Sunrise: " << sunrise << "C" << std::endl;
        std::cout << "Sunset: " << sunset << "" << std::endl;
        std::cout << "rainsum: " << rainsum << "mm" << std::endl;



    }

    };




class HistoricalWeather : public WeatherData {
private:
    vector<HistoricalWeather> historicalData;

public:

    std::string time;
    std::string temperature;
    std::string rain;
    std::string pressure;
    std::string cloudiness;
    std::string wind;
    std::string is_day;
    std::string radiation;


    // Getters
    std::string getTime() const { return time; }

    std::string getTemperature() const { return temperature; }

    std::string getRain() const { return rain; }

    std::string getPressure() const { return pressure; }

    std::string getCloudiness() const { return cloudiness; }

    std::string getWind() const { return wind; }

    std::string getIsDay() const { return is_day; }

    std::string getRadiation() const { return radiation; }



    // Setters
    void setTime(const std::string &t) { time = t; }

    void setTemperature(std::string temp) { temperature = temp; }

    void setRain(std::string p) { rain = p; }

    void setPressure(std::string p) { pressure = p; }

    void setCloudiness(std::string c) { cloudiness = c; }

    void setWind(std::string w) { wind = w; }

    void setIsDay(std::string day) { is_day = day; }

    void setRadiation(std::string rad) { radiation = rad; }




    HistoricalWeather() {}

    void displayTheData() override {
        cout << endl << "Historical Weather Data:\n";
        for (const auto &data: historicalData) {

        }
    }

    json fetchHistoricalWeather(double latitude, double longitude) {
        json historicalWeatherData;

        CURL *curl;
        CURLcode res;

        curl_global_init(CURL_GLOBAL_DEFAULT);
        curl = curl_easy_init();
        if (curl) {
            string url =
                    "https://archive-api.open-meteo.com/v1/archive?latitude=" + to_string(latitude) + "&longitude=" +
                    to_string(longitude) +
                    "&start_date=2024-04-06&end_date=2024-04-20&hourly=temperature_2m,rain,surface_pressure,wind_speed_10m,is_day,direct_radiation&daily=sunrise,sunset,rain_sum&models=best_match";
            curl_easy_setopt(curl, CURLOPT_URL, url.c_str());

            string response_data;
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_data);

            res = curl_easy_perform(curl);

            if (res != CURLE_OK) {
                cerr << "curl_easy_perform() failed: " << curl_easy_strerror(res) << endl;
            } else {
                cout << "Historical Weather Data retrieved successfully:\n";
               // cout << response_data << endl;

                // Parse the response data into JSON
                historicalWeatherData = json::parse(response_data);

                displayHistoricalWeather(response_data);
            }

            // Cleanup
            curl_easy_cleanup(curl);
        }
        curl_global_cleanup();

        return historicalWeatherData;
    }

    static size_t WriteCallback(void *contents, size_t size, size_t nmemb, string *data) {
        data->append((char *) contents, size * nmemb);
        return size * nmemb;
    }


    void displayHistoricalWeather( string& response_data) {
        json weatherData = json::parse(response_data);

        auto hourlyData = weatherData["hourly"];

        // Iterate over the temperatures vector
        for (size_t i = 0; i < hourlyData.size(); ++i) {
            HistoricalWeather dataPoint;

            // Extract data for each time point
            dataPoint.setTime(to_string(weatherData["hourly"]["time"][i]));
            dataPoint.setTemperature(to_string(weatherData["hourly"]["temperature_2m"][i]));
            dataPoint.setCloudiness(to_string(weatherData["hourly"]["cloud_cover"][i]));
            dataPoint.setRain(to_string(weatherData["hourly"]["rain"][i]));
            dataPoint.setPressure(to_string(weatherData["hourly"]["surface_pressure"][i]));
            dataPoint.setWind(to_string(weatherData["hourly"]["wind_speed_10m"][i]));
            dataPoint.setIsDay(to_string(weatherData["hourly"]["is_day"][i]));
            dataPoint.setRadiation(to_string(weatherData["hourly"]["direct_radiation"][i]));

            // Push the data point into the historical data vector
            historicalData.push_back(dataPoint);
        }

        // Iterate through the historicalData vector and output the data using getters
        for (const auto& dataPoint : historicalData) {
            std::cout << "Time: " << dataPoint.getTime() << std::endl;
            std::cout << "Temperature: " << dataPoint.getTemperature() << "C" << std::endl;
            std::cout << "Rain: " << dataPoint.getRain() << "%" << std::endl;
            std::cout << "Pressure: " << dataPoint.getPressure() << "hPa" << std::endl;
            std::cout << "Cloudiness: " << dataPoint.getCloudiness() << "%" << std::endl;
            std::cout << "Wind: " << dataPoint.getWind() << "km/h" << std::endl;
            std::cout << "Is Day: " << dataPoint.getIsDay() << std::endl;
            std::cout << "Radiation: " << dataPoint.getRadiation() << "W/m²" << std::endl;
            std::cout << std::endl;
        }
    }



};

    class AirQualityForecast : public WeatherData {
    private:
        vector<AirQualityForecast> airQualityData;

    public:
        std::string time;
        std::string pm10;
        std::string pm2_5;
        std::string dust;
        std::string uvindex;
        std::string european_aqi;



        // Getters
        std::string getTime() const { return time; }

        std::string getPM10() const { return pm10; }

        std::string getPM2_5() const { return pm2_5; }

        std::string getDust() const { return dust ; }

        std::string getUVIndex() const { return uvindex; }

        std::string getEuropean_aqi() const { return european_aqi ; }





        // Setters
        void setTime(const std::string& t) { time = t; }

        void setPM10(std::string p) { pm10 = p; }

        void setPM2_5(std::string p) { pm2_5 = p; }

        void setDust(std::string d) { dust = d; }

        void setUVIndex(std::string uv) { uvindex = uv; }

        void setEuropean_aqi(std::string aqi) { european_aqi = aqi; }

        // Method to display air quality forecast data
        void displayTheData() override {
            cout << endl << "Air Quality Forecast Data:\n";
            for (const auto &data : airQualityData) {

            }
        }

        // Method to fetch air quality forecast data from API
        json fetchAirQualityForecast(double latitude, double longitude) {
            json airQualityForecastData;

            CURL *curl;
            CURLcode res;

            curl_global_init(CURL_GLOBAL_DEFAULT);
            curl = curl_easy_init();
            if (curl) {
                string url =
                        "https://air-quality-api.open-meteo.com/v1/air-quality?latitude=" + to_string(latitude) + "&longitude=" +
                        to_string(longitude) + "&hourly=pm10,pm2_5,dust,uv_index,european_aqi";
                curl_easy_setopt(curl, CURLOPT_URL, url.c_str());

                string response_data;
                curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
                curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_data);

                res = curl_easy_perform(curl);

                if (res != CURLE_OK) {
                    cerr << "curl_easy_perform() failed: " << curl_easy_strerror(res) << endl;
                } else {
                    cout << "Air Quality Forecast Data retrieved successfully:\n";
                    cout << response_data << endl;

                    // Parse the response data into JSON
                    airQualityForecastData = json::parse(response_data);
                    displayAirQualityForecast(response_data);
                }

                // Cleanup
                curl_easy_cleanup(curl);
            }
            curl_global_cleanup();

            return airQualityForecastData;
        }

        // Static method for CURL write callback
        static size_t WriteCallback(void *contents, size_t size, size_t nmemb, string *data) {
            data->append((char *)contents, size * nmemb);
            return size * nmemb;
        }

        // Method to display air quality forecast data after parsing
        void displayAirQualityForecast( string& response_data) {
            json qualityData = json::parse(response_data);

            auto list = qualityData["list"];

            for (size_t i = 0; i < list.size(); ++i) {
                AirQualityForecast dataPoint;

                dataPoint.setTime(to_string(qualityData["list"]["time"][i]));
                dataPoint.setPM10(to_string(qualityData["list"]["pm10"][i]));
                dataPoint.setPM2_5(to_string(qualityData["list"]["pm2_5"][i]));
                dataPoint.setDust(to_string(qualityData["list"]["dust"][i]));
                dataPoint.setUVIndex(to_string(qualityData["list"]["uvi_index"][i]));
                dataPoint.setEuropean_aqi(to_string(qualityData["list"]["european_aqi"][i]));

                airQualityData.push_back(dataPoint);
            }


            // Iterate through the airQualityData vector and output the data using getters
            for (const auto& dataPoint : airQualityData) {
                std::cout << "Time: " << dataPoint.getTime() << std::endl;
                std::cout << "PM10: " << dataPoint.getPM10()<<"μg/m³" << std::endl;
                std::cout << "PM2.5: " << dataPoint.getPM2_5() << "μg/m³"<< std::endl;
                std::cout << "Dust: " << dataPoint.getDust() << "μg/m³" << std::endl;
                std::cout << "UV Index: " << dataPoint.getUVIndex() << std::endl;
                std::cout << "European AQI: " << dataPoint.getEuropean_aqi()<<"EAQI" << std::endl;

            }

        }
    };

    class LocationManager {
    private:
        vector<Location> locations;

    public:
        void addLocation(const Location &loc) {
            locations.push_back(loc);
            cout << "Location added successfully.\n";
        }

        void modifyLocation(int id, const Location &newLoc) {
            auto it = find_if(locations.begin(), locations.end(), [id](const Location &loc) {
                return loc.id == id;
            });
            if (it != locations.end()) {
                *it = newLoc;
                cout << "Location modified successfully.\n";
            } else {
                cout << "Location not found.\n";
            }
        }

        void removeLocation(int id) {
            auto it = remove_if(locations.begin(), locations.end(), [id](const Location &loc) {
                return loc.id == id;
            });
            if (it != locations.end()) {
                locations.erase(it, locations.end());
                cout << "Location removed successfully.\n";
            } else {
                cout << "Location not found.\n";
            }
        }

        void searchLocationByName(const string &name) {
            bool found = false;
            for (const auto &loc: locations) {
                if (loc.name == name) {
                    cout << "Location Found: ID=" << loc.id << ", Name=" << loc.name << ", Latitude=" << loc.latitude
                         << ", Longitude=" << loc.longitude << endl;
                    found = true;
                }
            }
            if (!found) {
                cout << "Location not found.\n";
            }
        }

        void addToFavorite(int id) {
            auto it = find_if(locations.begin(), locations.end(), [id](const Location &loc) {
                return loc.id == id;
            });
            if (it != locations.end()) {
                it->isFavorite = true;
                cout << "Location " << it->name << " is now marked as favorite.\n";
            } else {
                cout << "Location not found.\n";
            }
        }

        void displayFavoriteLocations() {
            bool found = false;
            for (const auto &loc: locations) {
                if (loc.isFavorite) {
                    if (!found) {
                        cout << "Favorite Locations:\n";
                        found = true;
                    }
                    cout << "ID: " << loc.id << ", Name: " << loc.name << ", Latitude: " << loc.latitude
                         << ", Longitude: " << loc.longitude << endl;
                }
            }
            if (!found) {
                cout << "No favorite locations found.\n";
            }
        }

        void displayAllLocations() {
            if (locations.empty()) {
                cout << "No locations available.\n";
            } else {
                cout << "All Locations:\n";
                for (const auto &loc: locations) {
                    cout << "ID: " << loc.id << ", Name: " << loc.name << ", Latitude: " << loc.latitude
                         << ", Longitude: " << loc.longitude << endl;
                }
            }
        }
    };



void displayMenu() {
    cout << "\n1. Location Management\n";
    cout << "2. Display Weather Forecast\n";
    cout << "3. Display Historical Weather\n";
    cout << "4. Display Air Quality Forecast\n";
    cout << "5. Export Data as CSV\n";
    cout << "6. Export Data as JSON\n";
    cout << "7. Exit\n";
    cout << "\nChoose the Operation: ";
}

void displayLocationSubMenu() {
    cout << "\nLocation Management Options:\n";
    cout << "1. Add Location\n";
    cout << "2. Modify Location\n";
    cout << "3. Remove Location\n";
    cout << "4. Search Location by Name\n";
    cout << "5. Display All Locations\n";
    cout << "6. Add to Favorites\n";
    cout << "7. Display Favorite Locations\n";
    cout << "8. Back\n";
    cout << "Choose an Option: ";
}


// Function to display weather forecast options
    void displayWeatherForecastMenu() {
        cout << "\nDisplay Weather Forecast Options:\n";
        cout << "1. Hourly Weather Forecast\n";
        cout << "2. Daily Weather Forecast\n";
        cout << "Choose the Forecast Type: ";
    }


int main() {
    LocationManager locationManager;
    int mainOption;

    do {
        displayMenu();
        while (!(cin >> mainOption)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInput must be an integer: ";
        }

        switch (mainOption) {
            case 1: {
                int locationOption;
                do {
                    displayLocationSubMenu();
                    while (!(cin >> locationOption)) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "\nInput must be an integer: ";
                        displayLocationSubMenu();
                    }
                    switch (locationOption) {
                        case 1: {
                            Location loc;
                            cout << "\nFill out the requirements to add the location:\n";
                            cout << "\n\tID: ";
                            while (!(cin >> loc.id)) {
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                cout << "\nInvalid input. Enter a valid ID: ";
                            }
                            cout << "\n\tName: ";
                            cin >> ws;
                            getline(cin, loc.name);
                            cout << "\n\tLatitude: ";
                            while (!(cin >> loc.latitude)) {
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                cout << "\nInvalid input. Enter a valid Latitude: ";
                            }
                            cout << "\n\tLongitude: ";
                            while (!(cin >> loc.longitude)) {
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                cout << "\nInvalid input. Enter a valid Longitude: ";
                            }
                            locationManager.addLocation(loc);
                            break;
                        }
                        case 2: {
                            Location loc;
                            int id;
                            cout << "\nEnter the ID of the location you want to modify: ";
                            while (!(cin >> id)) {
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                cout << "\nInvalid input. Enter a valid ID: ";
                            }
                            cout << "\nEnter the new details of the location:\n";
                            cout << "\n\tNew ID: ";
                            while (!(cin >> loc.id)) {
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                cout << "\nInvalid input. Enter a valid ID: ";
                            }
                            cout << "\n\tNew Name: ";
                            cin >> ws;
                            getline(cin, loc.name);
                            cout << "\n\tNew Latitude: ";
                            while (!(cin >> loc.latitude)) {
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                cout << "\nInvalid input. Enter a valid Latitude: ";
                            }
                            cout << "\n\tNew Longitude: ";
                            while (!(cin >> loc.longitude)) {
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                cout << "\nInvalid input. Enter a valid Longitude: ";
                            }
                            locationManager.modifyLocation(id, loc);
                            break;


                        }
                        case 3: {
                            int id;
                            cout << "\nEnter ID of location you want to remove: ";
                            while (!(cin >> id)) {
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                cout << "\nInvalid input. Enter a valid ID: ";
                            }
                            locationManager.removeLocation(id);
                            break;
                        }
                        case 4: {
                            string name;
                            cout << "\nEnter Name of location to search: ";
                            cin >> ws;
                            getline(cin, name);
                            locationManager.searchLocationByName(name);
                            break;
                        }
                        case 5: {
                            locationManager.displayAllLocations();
                            break;
                        }
                        case 6: {
                            int id;
                            cout << "\nEnter the ID of the location you want to add as favorite: ";
                            while (!(cin >> id)) {
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                cout << "\nInvalid input. Enter a valid ID: ";
                            }
                            locationManager.addToFavorite(id);
                            break;
                        }
                        case 7: {
                            locationManager.displayFavoriteLocations();
                            break;
                        }
                        case 8: {
                            break;
                        }
                        default: {
                            cout << "\nChoose from the given values.\n";
                            break;
                        }
                    }
                } while (locationOption != 8);
                break;
            }
            case 2: {
                double lat, lon;
                cout << "\nEnter latitude and longitude to fetch weather forecast data: ";
                cin >> lat >> lon;

                WeatherForecast weatherForecast;
                weatherForecast.fetchWeatherData(lat, lon);

                displayWeatherForecastMenu();
                int forecastOption;
                cin >> forecastOption;
                switch (forecastOption) {
                    case 1: {
                        // Display hourly weather forecast
                        /*weatherForecast.displayHourlyWeather();*/
                        weatherForecast.fetchWeatherData(lat, lon);
                        break;
                    }
                    case 2: {
                        // Display daily weather forecast
                        weatherForecast.fetchDailyWeatherData(lat, lon);
                        break;
                    }
                    default: {
                        cout << "\nInvalid option for weather forecast.\n";
                        break;
                    }
                }
                break;
            }
            case 3: {
                double lat, lon;
                cout << "\nEnter latitude and longitude to fetch historical weather data: ";
                cin >> lat >> lon;

                HistoricalWeather historicalWeather;
                historicalWeather.fetchHistoricalWeather(lat, lon);
                break;
            }
            case 4: {
                double lat, lon;
                cout << "\nEnter latitude and longitude to fetch air quality forecast data: ";
                cin >> lat >> lon;

                AirQualityForecast airQualityForecast;
                airQualityForecast.fetchAirQualityForecast(lat, lon);
                break;
            }
            case 5: {
                json weatherData;



                WeatherForecast weatherForecast;
                weatherForecast.exportToCSV(weatherData, "weather_data.csv");
                break;
            }
            case 6: {
                json weatherData;



                WeatherForecast weatherForecast;
                weatherForecast.exportToJSON(weatherData, "weather_data.json");
                break;
            }
            case 7: {
                cout << "\nExiting program.\n";
                break;
            }
            default: {
                cout << "\nChoose from the given values.\n";
                break;
            }
        }
    } while (mainOption != 7);

    return 0;
};
