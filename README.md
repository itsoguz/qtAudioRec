qtAudioRec: Audio recorder, developed with Qt6 Framework using c++. Instead of using FFmpeg, I used native Qt Multimedia class.

Native Qt Multimedia will depend on multimedia plugins. On Windows, you might need FFmpeg. On linux, I have both FFmpeg and gstreamer plugins and by default it captures with FFmpeg.

