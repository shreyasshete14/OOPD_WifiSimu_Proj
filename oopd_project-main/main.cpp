
#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <numeric>
#include <iomanip>
#include <cmath>
#include <memory>
#include <stdexcept>

// Custom Exception Classes
class WiFiSimulationException : public std::runtime_error {
public:
    explicit WiFiSimulationException(const std::string& message) 
        : std::runtime_error("WiFi Simulation Error: " + message) {}
};

class InvalidConfigurationException : public WiFiSimulationException {
public:
    explicit InvalidConfigurationException(const std::string& message) 
        : WiFiSimulationException("Invalid Configuration: " + message) {}
};

// Template Signal Quality Model
template <typename DistanceType = double, typename SNRType = double>
class SignalQualityModel {
private:
    SNRType base_snr_;
    mutable std::mt19937 noise_gen_;

public:
    SignalQualityModel(SNRType base_snr = 20.0) 
        : base_snr_(base_snr), noise_gen_(std::random_device{}()) {}

    template <typename UserCountType = int>
    SNRType calculateSignalQuality(DistanceType distance, UserCountType num_users) const {
        try {
            const double PATH_LOSS_EXPONENT = 2.7;
            double path_loss = std::pow(distance, PATH_LOSS_EXPONENT);
            
            double interference = 1.0 - (std::log(num_users + 1) / std::log(100.0)) * 0.5;
            
            std::normal_distribution<> noise(0, 2.0);
            
            return std::max(0.0, 
                base_snr_ - 10 * std::log10(path_loss) * interference + noise(noise_gen_)
            );
        }
        catch (const std::exception& e) {
            std::cerr << "Signal Quality Calculation Error: " << e.what() << std::endl;
            return base_snr_;
        }
    }
};

// Enum for WiFi Technologies
enum class WiFiTechnology {
    CSMA_CA,   // WiFi 4
    MU_MIMO,   // WiFi 5
    OFDMA      // WiFi 6
};

// Template Packet Class
template <typename T = size_t>
class Packet {
private:
    T size_;
    WiFiTechnology tech_;

public:
    Packet(T size = 1024, WiFiTechnology tech = WiFiTechnology::CSMA_CA) 
        : size_(size), tech_(tech) {
        if (size_ <= 0) {
            throw InvalidConfigurationException("Packet size must be positive");
        }
    }

    template <typename BandwidthType, typename CodingRateType>
    double calculateTransmissionTime(BandwidthType bandwidth, CodingRateType coding_rate) const {
        try {
            const int bits_per_symbol = 8;
            double net_data_rate = static_cast<double>(bandwidth) * bits_per_symbol * static_cast<double>(coding_rate);
            
            if (net_data_rate <= 0) {
                throw InvalidConfigurationException("Invalid bandwidth or coding rate");
            }
            
            return (size_ * 8.0) / net_data_rate;
        }
        catch (const std::exception& e) {
            std::cerr << "Transmission Time Calculation Error: " << e.what() << std::endl;
            return 0.0;
        }
    }

    T getSize() const { return size_; }
    WiFiTechnology getTechnology() const { return tech_; }
};

// Template Performance Metrics
template <typename MetricType = double>
class PerformanceMetrics {
private:
    std::vector<MetricType> latencies_;
    MetricType total_throughput_ = 0.0;

public:
    template <typename T>
    void addLatency(T latency) { 
        latencies_.push_back(static_cast<MetricType>(latency)); 
    }

    template <typename T>
    void addThroughput(T throughput) { 
        total_throughput_ += static_cast<MetricType>(throughput); 
    }

    void displayMetrics(int num_users, WiFiTechnology tech) const {
        try {
            if (latencies_.empty()) {
                throw WiFiSimulationException("No metrics collected");
            }

            MetricType avg_latency = std::accumulate(latencies_.begin(), latencies_.end(), 0.0) / latencies_.size();
            MetricType max_latency = *std::max_element(latencies_.begin(), latencies_.end());
            MetricType normalized_throughput = total_throughput_ / (num_users > 0 ? num_users : 1);

            std::cout << std::fixed << std::setprecision(2);
            std::string tech_name = (tech == WiFiTechnology::CSMA_CA) ? "CSMA/CA (WiFi 4)" :
                                    (tech == WiFiTechnology::MU_MIMO) ? "MU-MIMO (WiFi 5)" :
                                    "OFDMA (WiFi 6)";

            std::cout << "\n--- " << tech_name << " Simulation ---\n";
            std::cout << "Users: " << num_users << "\n";
            std::cout << "Normalized Throughput: " << (normalized_throughput / 1e6) << " Mbps\n";
            std::cout << "Average Latency: " << avg_latency * 1000 << " ms\n";
            std::cout << "Maximum Latency: " << max_latency * 1000 << " ms\n";
        }
        catch (const std::exception& e) {
            std::cerr << "Metrics Display Error: " << e.what() << std::endl;
        }
    }

    void reset() {
        latencies_.clear();
        total_throughput_ = 0.0;
    }
};

// Template Base Access Point
template <typename PacketType = Packet<>, typename MetricsType = PerformanceMetrics<>>
class WiFiAccessPoint {
protected:
    double bandwidth_;
    std::vector<PacketType> packets_;
    const double CODING_RATE = 5.0 / 6.0;

public:
    template <typename T = double>
    explicit WiFiAccessPoint(T bandwidth) : bandwidth_(static_cast<double>(bandwidth)) {
        if (bandwidth_ <= 0) {
            throw InvalidConfigurationException("Bandwidth must be positive");
        }
    }

    template <typename NumUsersType = int, typename PacketSizeType = size_t>
    void addUsers(NumUsersType num_users, PacketSizeType packet_size = 1024) {
        try {
            if (num_users <= 0) {
                throw InvalidConfigurationException("Number of users must be positive");
            }

            packets_.clear();
            for (NumUsersType i = 0; i < num_users; ++i) {
                packets_.emplace_back(packet_size);
            }
        }
        catch (const std::exception& e) {
            std::cerr << "User Addition Error: " << e.what() << std::endl;
        }
    }

    virtual void simulate(MetricsType& metrics) = 0;
    virtual ~WiFiAccessPoint() = default;
};

// CSMA/CA Access Point
class CSMA_CA_AccessPoint : public WiFiAccessPoint<> {
public:
    using WiFiAccessPoint<>::WiFiAccessPoint;

    void simulate(PerformanceMetrics<>& metrics) override {
        for (const auto& packet : packets_) {
            double transmission_time = packet.calculateTransmissionTime(bandwidth_, CODING_RATE);
            double backoff_time = packets_.size() > 1 ? 0.01 * packets_.size() : 0;
            metrics.addLatency(transmission_time + backoff_time);

            double throughput = (packet.getSize() * 8.0) / transmission_time;
            throughput /= std::sqrt(packets_.size()); 
            metrics.addThroughput(throughput);
        }
    }
};

// MU-MIMO Access Point
class MU_MIMO_AccessPoint : public WiFiAccessPoint<> {
private:
    static constexpr double MAX_PARALLEL_USERS = 4.0;
    static constexpr double PARALLEL_TIME = 0.015;
    static constexpr double BROADCAST_TIME = 0.001;
    static constexpr double CSI_PACKET_SIZE = 200;

public:
    using WiFiAccessPoint<>::WiFiAccessPoint;

    void simulate(PerformanceMetrics<>& metrics) override {
        metrics.addLatency(BROADCAST_TIME);

        double csi_time = CSI_PACKET_SIZE * 8.0 / (bandwidth_ * CODING_RATE);
        metrics.addLatency(csi_time * packets_.size());

        double effective_parallelism = std::min(MAX_PARALLEL_USERS, static_cast<double>(packets_.size()));
        size_t remaining_users = packets_.size();
        double total_throughput = 0.0;

        while (remaining_users > 0) {
            size_t users_in_cycle = std::min(static_cast<size_t>(effective_parallelism), remaining_users);
            remaining_users -= users_in_cycle;

            for (size_t i = 0; i < users_in_cycle; ++i) {
                double per_user_bandwidth = bandwidth_ / effective_parallelism;
                double transmission_time = packets_[i].calculateTransmissionTime(per_user_bandwidth, CODING_RATE);
                transmission_time = std::min(transmission_time, PARALLEL_TIME);

                metrics.addLatency(transmission_time);
                double throughput = (packets_[i].getSize() * 8.0) / transmission_time;
                total_throughput += throughput;
            }
        }

        metrics.addThroughput(total_throughput);
    }
};

// OFDMA Access Point
class OFDMA_AccessPoint : public WiFiAccessPoint<> {
private:
    static const inline std::vector<double> SUB_CHANNELS = {2e6, 4e6, 10e6};

public:
    using WiFiAccessPoint<>::WiFiAccessPoint;

    void simulate(PerformanceMetrics<>& metrics) override {
        const double ALLOCATION_TIME = 0.005;
        for (size_t i = 0; i < packets_.size(); ++i) {
            double sub_channel = SUB_CHANNELS[i % SUB_CHANNELS.size()];
            double transmission_time = packets_[i].calculateTransmissionTime(sub_channel, CODING_RATE);
            transmission_time = std::min(transmission_time, ALLOCATION_TIME);
            metrics.addLatency(transmission_time);

            double throughput = (packets_[i].getSize() * 8.0) / transmission_time;
            metrics.addThroughput(throughput);
        }
    }
};

// Simulation Runner
template <typename AccessPointType = WiFiAccessPoint<>, typename MetricsType = PerformanceMetrics<>>
class SimulationRunner {
public:
    static void run() {
        try {
            const double BANDWIDTH = 20e6;
            const std::vector<int> USER_COUNTS = {1, 10, 100};
            MetricsType metrics;

            for (int users : USER_COUNTS) {
                AccessPointType* wifi_aps[] = {
                    new CSMA_CA_AccessPoint(BANDWIDTH),
                    new MU_MIMO_AccessPoint(BANDWIDTH),
                    new OFDMA_AccessPoint(BANDWIDTH)
                };

                WiFiTechnology techs[] = {
                    WiFiTechnology::CSMA_CA,
                    WiFiTechnology::MU_MIMO,
                    WiFiTechnology::OFDMA
                };

                for (size_t i = 0; i < 3; ++i) {
                    wifi_aps[i]->addUsers(users);
                    wifi_aps[i]->simulate(metrics);
                    metrics.displayMetrics(users, techs[i]);
                    metrics.reset();
                    delete wifi_aps[i];
                }
            }
        }
        catch (const std::exception& e) {
            std::cerr << "Simulation Runner Error: " << e.what() << std::endl;
        }
    }
};

int main() {
    try {
        SimulationRunner<>::run();
    }
    catch (const std::exception& e) {
        std::cerr << "Main Simulation Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
