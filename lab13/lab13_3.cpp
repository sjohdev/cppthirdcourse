
/*
    Key Points
    - Virtual functions enable polymorphism - base class pointers can call derived class methods dynamically

    - Pure virtual functions create abstract classes - prevent instantiation while defining interface contracts

    - Dynamic binding resolves method calls at runtime - vtables enable efficient polymorphic dispatch

    - RTTI provides runtime type identification - dynamic_cast and typeid enable safe type-specific operations

    - Open/Closed Principle supports extensibility - add new functionality without modifying existing code

    - Smart pointers manage polymorphic objects safely - automatic cleanup prevents memory leaks


    Common Mistakes to Avoid
    - Forgetting virtual destructors in base classes designed for inheritance

    - Using dynamic_cast unnecessarily instead of relying on virtual functions

    - Creating virtual function overhead in performance-critical inner loops

    - Not making pure virtual functions when base implementation doesn't make sense

    - Mixing ownership models when using polymorphic containers

    - Overusing RTTI instead of designing proper virtual interfaces
*/


// New media type - demonstrates extensibility
class StreamingMedia : public MediaFile {
private:
    string streamURL;
    int bandwidth;      // in Mbps
    bool isLive;    
public:
    StreamingMedia(const string& name, const string& url, int bw, bool live) 
        : MediaFile(name, live ? 0 : 3600, 0), // Live streams have unknown duration
          streamURL(url), bandwidth(bw), isLive(live) {
        cout << "StreamingMedia created: " << (live ? "Live" : "On-demand") << " stream" << endl;
    }    
    ~StreamingMedia() {
        cout << "StreamingMedia destroyed: " << filename << endl;
    }    
    void play() const override {
        cout << "📡 Streaming: " << filename << endl;
        cout << "URL: " << streamURL << endl;
        cout << "Bandwidth: " << bandwidth << " Mbps" << endl;
        cout << "Mode: " << (isLive ? "Live broadcast" : "On-demand") << endl;
    }    
    void pause() const override {
        if (isLive) {
            cout << "⚠️ Cannot pause live stream: " << filename << endl;
        } else {
            cout << "⏸️ Stream paused: " << filename << endl;
        }
    }    
    void stop() const override {
        cout << "🔌 Stream stopped: " << filename << endl;
    }    
    string getMediaType() const override {
        return isLive ? "Live Stream" : "Streaming Media";
    }    
    void displayInfo() const override {
        MediaFile::displayInfo();  // Call base implementation
        cout << "Stream URL: " << streamURL << endl;
        cout << "Bandwidth: " << bandwidth << " Mbps" << endl;
        cout << "Type: " << (isLive ? "Live" : "On-demand") << endl;
    }    
    // Streaming-specific methods
    void changeQuality(int newBandwidth) const {
        cout << "📊 Stream quality changed to " << newBandwidth << " Mbps" << endl;
    }    
    void bufferContent() const {
        if (!isLive) {
            cout << "📥 Buffering content for smooth playback..." << endl;
        }
    }    
    string getStreamURL() const { return streamURL; }
    int getBandwidth() const { return bandwidth; }
    bool getIsLive() const { return isLive; }
};
// Another extension - Podcast media
class PodcastEpisode : public MediaFile {
private:
    string showName;
    int episodeNumber;
    string description;    
public:
    PodcastEpisode(const string& episode, const string& show, int epNum, 
                   double dur, const string& desc) 
        : MediaFile(episode, dur, 50000000), // ~50MB typical
          showName(show), episodeNumber(epNum), description(desc) {
        cout << "PodcastEpisode created: " << show << " #" << epNum << endl;
    }    
    ~PodcastEpisode() {
        cout << "PodcastEpisode destroyed: " << filename << endl;
    }    
    void play() const override {
        cout << "🎙️ Playing podcast: " << showName << endl;
        cout << "Episode #" << episodeNumber << ": " << filename << endl;
        cout << "Description: " << description << endl;
    }    
    void pause() const override {
        cout << "⏸️ Podcast paused: " << filename << endl;
    }    
    void stop() const override {
        cout << "⏹️ Podcast stopped: " << filename << endl;
    }    
    string getMediaType() const override {
        return "Podcast Episode";
    }    
    void displayInfo() const override {
        MediaFile::displayInfo();
        cout << "Show: " << showName << endl;
        cout << "Episode: #" << episodeNumber << endl;
        cout << "Description: " << description << endl;
    }    
    // Podcast-specific methods
    void skipIntro() const {
        cout << "⏩ Skipping intro for " << filename << endl;
    }    
    void setPlaybackSpeed(double speed) const {
        cout << "🎛️ Playback speed set to " << speed << "x for " << filename << endl;
    }    
    string getShowName() const { return showName; }
    int getEpisodeNumber() const { return episodeNumber; }
};
// Factory function for creating different media types
unique_ptr<MediaFile> createMediaFile(const string& type, const vector<string>& params) {
    if (type == "audio" && params.size() >= 5) {
        return make_unique<AudioFile>(params[0], stod(params[1]), stol(params[2]), 
                                     stoi(params[3]), params[4]);
    }
    else if (type == "video" && params.size() >= 6) {
        return make_unique<VideoFile>(params[0], stod(params[1]), stol(params[2]), 
                                     params[3], stoi(params[4]), params[5]);
    }
    else if (type == "stream" && params.size() >= 4) {
        return make_unique<StreamingMedia>(params[0], params[1], stoi(params[2]), 
                                          params[3] == "true");
    }
    else if (type == "podcast" && params.size() >= 5) {
        return make_unique<PodcastEpisode>(params[0], params[1], stoi(params[2]), 
                                          stod(params[3]), params[4]);
    }    
    return nullptr;
}

