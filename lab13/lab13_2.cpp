#include <memory>
#include <iostream>
#include <vector>

using namespace std;

// MediaFIle class definitions here..

//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////
// Media player engine for polymorphic operations
class MediaPlayerEngine {
private:
    vector<unique_ptr<MediaFile>> playlist;
    int currentTrack;
    bool isPlaying;    
public:
    MediaPlayerEngine() : currentTrack(-1), isPlaying(false) {
        cout << "MediaPlayerEngine initialized" << endl;
    }    
    ~MediaPlayerEngine() {
        cout << "MediaPlayerEngine shutting down" << endl;
    }    
    // Add media to playlist
    void addMedia(unique_ptr<MediaFile> media) {
        cout << "Added to playlist: " << media->getFilename() << endl;
        playlist.push_back(move(media));
    }    
    // Polymorphic playback - works with any MediaFile type
    void playAll() const {
        cout << "\n🎼 Playing entire playlist:" << endl;
        for (const auto& media : playlist) {
            cout << "\n--- Now Playing ---" << endl;
            media->displayInfo();        // Virtual call
            media->play();              // Virtual call - dynamic binding
            cout << "-------------------" << endl;
        }
    }    
    // RTTI demonstration with type-specific behavior
    void playWithEnhancements(int index) const {
        if (index < 0 || index >= playlist.size()) {
            cout << "Invalid track index!" << endl;
            return;
        }        
        MediaFile* media = playlist[index].get();        
        cout << "\n🚀 Enhanced playback with RTTI:" << endl;
        media->displayInfo();
        media->play();        
        // Use RTTI for type-specific enhancements
        if (auto* audio = dynamic_cast<AudioFile*>(media)) {
            cout << "Audio-specific enhancements:" << endl;
            cout << "  Type detected: " << typeid(*audio).name() << endl;
            audio->adjustVolume(75);            
            if (audio->getAudioFormat() == "MP3") {
                cout << "  Applied MP3 equalizer preset" << endl;
            }
        }
        else if (auto* video = dynamic_cast<VideoFile*>(media)) {
            cout << "Video-specific enhancements:" << endl;
            cout << "  Type detected: " << typeid(*video).name() << endl;
            video->changeQuality("1080p");            
            if (video->getFrameRate() > 30) {
                cout << "  Enabled smooth motion interpolation" << endl;
            }
        }
        else {
            cout << "Unknown media type: " << typeid(*media).name() << endl;
        }
    }    
    // Demonstrate virtual function table concepts
    void analyzeVirtualDispatch() const {
        cout << "\n🔍 Virtual Function Analysis:" << endl;        
        for (size_t i = 0; i < playlist.size(); ++i) {
            MediaFile* media = playlist[i].get();  // Thats a legacy pointer! Why not a unique pointer??          
            cout << "\nTrack " << (i+1) << ":" << endl;
            cout << "  Object address: " << media << endl;
            cout << "  TypeID: " << typeid(*media).name() << endl;
            cout << "  Virtual dispatch test:" << endl;            
            // These calls go through vtable lookup
            cout << "    getMediaType(): " << media->getMediaType() << endl;            
            // Demonstrate polymorphic container behavior
            cout << "  Polymorphic behavior confirmed ✓" << endl;
        }
    }    
    // Get playlist statistics
    void showPlaylistStats() const {
        cout << "\n📊 Playlist Statistics:" << endl;
        cout << "Total files: " << playlist.size() << endl;        
        int audioCount = 0, videoCount = 0;
        double totalDuration = 0;
        long totalSize = 0;        
        for (const auto& media : playlist) {
            totalDuration += media->getDuration();
            totalSize += media->getFileSize();            
            // Count by type using RTTI
            if (dynamic_cast<AudioFile*>(media.get())) {
                audioCount++;
            } else if (dynamic_cast<VideoFile*>(media.get())) {
                videoCount++;
            }
        }        
        cout << "Audio files: " << audioCount << endl;
        cout << "Video files: " << videoCount << endl;
        cout << "Total duration: " << totalDuration << " seconds" << endl;
        cout << "Total size: " << totalSize << " bytes" << endl;
    }    
    size_t getPlaylistSize() const { return playlist.size(); }
};
// Utility function for media player operations
void demonstratePolymorphicBehavior(const vector<unique_ptr<MediaFile>>& mediaFiles) {
    cout << "\n🎭 Polymorphic Behavior Demonstration:" << endl;    
    for (const auto& media : mediaFiles) {
        cout << "\n" << string(40, '-') << endl;        
        // Polymorphic calls - same interface, different behavior
        media->displayInfo();
        media->play();
        media->pause();
        media->stop();        
        cout << string(40, '-') << endl;
    }
}

/*int main() { 
    VideoFile vfile = VideoFile("vid1", 5, 3, "super-high", 60, "H264");
    cout << "My media type: " << vfile.getMediaType() << endl;
    return 0; 
}*/
