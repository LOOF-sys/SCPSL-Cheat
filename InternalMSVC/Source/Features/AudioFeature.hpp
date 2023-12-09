#pragma once

#define LEAK_BANDS 19
#define ANALYSIS_BUF_SIZE 720
#define NB_TBANDS 18
#define NB_FRAMES 8
#define MAX_NEURONS 32
#define DETECT_SIZE 100
#define MAX_ENCODER_BUFFER 480

typedef struct {
    /* I:   Number of channels; 1/2                                                         */
    int32_t nChannelsAPI;

    /* I:   Number of channels; 1/2                                                         */
    int32_t nChannelsInternal;

    /* I:   Input signal sampling rate in Hertz; 8000/12000/16000/24000/32000/44100/48000   */
    int32_t API_sampleRate;

    /* I:   Maximum internal sampling rate in Hertz; 8000/12000/16000                       */
    int32_t maxInternalSampleRate;

    /* I:   Minimum internal sampling rate in Hertz; 8000/12000/16000                       */
    int32_t minInternalSampleRate;

    /* I:   Soft request for internal sampling rate in Hertz; 8000/12000/16000              */
    int32_t desiredInternalSampleRate;

    /* I:   Number of samples per packet in milliseconds; 10/20/40/60                       */
    int payloadSize_ms;

    /* I:   Bitrate during active speech in bits/second; internally limited                 */
    int32_t bitRate;

    /* I:   Uplink packet loss in percent (0-100)                                           */
    int packetLossPercentage;

    /* I:   Complexity mode; 0 is lowest, 10 is highest complexity                          */
    int complexity;

    /* I:   Flag to enable in-band Forward Error Correction (FEC); 0/1                      */
    int useInBandFEC;

    /* I:   Flag to actually code in-band Forward Error Correction (FEC) in the current packet; 0/1 */
    int LBRR_coded;

    /* I:   Flag to enable discontinuous transmission (DTX); 0/1                            */
    int useDTX;

    /* I:   Flag to use constant bitrate                                                    */
    int useCBR;

    /* I:   Maximum number of bits allowed for the frame                                    */
    int maxBits;

    /* I:   Causes a smooth downmix to mono                                                 */
    int toMono;

    /* I:   Opus encoder is allowing us to switch bandwidth                                 */
    int opusCanSwitch;

    /* I: Make frames as independent as possible (but still use LPC)                        */
    int reducedDependency;

    /* O:   Internal sampling rate used, in Hertz; 8000/12000/16000                         */
    int32_t internalSampleRate;

    /* O: Flag that bandwidth switching is allowed (because low voice activity)             */
    int allowBandwidthSwitch;

    /* O:   Flag that SILK runs in WB mode without variable LP filter (use for switching between WB/SWB/FB) */
    int inWBmodeWithoutVariableLP;

    /* O:   Stereo width */
    int stereoWidth_Q14;

    /* O:   Tells the Opus encoder we're ready to switch                                    */
    int switchReady;

    /* O: SILK Signal type */
    int signalType;

    /* O: SILK offset (dithering) */
    int offset;
} silk_EncControlStruct;
typedef struct {
    int valid;
    float tonality;
    float tonality_slope;
    float noisiness;
    float activity;
    float music_prob;
    float music_prob_min;
    float music_prob_max;
    int   bandwidth;
    float activity_probability;
    float max_pitch_ratio;
    /* Store as Q6 char to save space. */
    unsigned char leak_boost[LEAK_BANDS];
} AnalysisInfo;
typedef struct {
    int arch;
    int application;
    int32_t Fs;
    float angle[240];
    float d_angle[240];
    float d2_angle[240];
    float inmem[ANALYSIS_BUF_SIZE];
    int   mem_fill;                      /* number of usable samples in the buffer */
    float prev_band_tonality[NB_TBANDS];
    float prev_tonality;
    int prev_bandwidth;
    float E[NB_FRAMES][NB_TBANDS];
    float logE[NB_FRAMES][NB_TBANDS];
    float lowE[NB_TBANDS];
    float highE[NB_TBANDS];
    float meanE[NB_TBANDS + 1];
    float mem[32];
    float cmean[8];
    float std[9];
    float Etracker;
    float lowECount;
    int E_count;
    int count;
    int analysis_offset;
    int write_pos;
    int read_pos;
    int read_subframe;
    float hp_ener_accum;
    int initialized;
    float rnn_state[MAX_NEURONS];
    float downmix_state[3];
    AnalysisInfo info[DETECT_SIZE];
} TonalityAnalysisState;
typedef struct {
    float XX, XY, YY;
    float smoothed_width;
    float max_follower;
} StereoWidthState;
struct OpusEncoder {
    int          celt_enc_offset;
    int          silk_enc_offset;
    silk_EncControlStruct silk_mode;
    int          application;
    int          channels;
    int          delay_compensation;
    int          force_channels;
    int          signal_type;
    int          user_bandwidth;
    int          max_bandwidth;
    int          user_forced_mode;
    int          voice_ratio;
    int32_t   Fs;
    int          use_vbr;
    int          vbr_constraint;
    int          variable_duration;
    int32_t   bitrate_bps;
    int32_t   user_bitrate_bps;
    int          lsb_depth;
    int          encoder_buffer;
    int          lfe;
    int          arch;
    int          use_dtx;                 /* general DTX for both SILK and CELT */
    int          fec_config;
    TonalityAnalysisState analysis;

    int          stream_channels;
    int16_t   hybrid_stereo_width_Q14;
    int32_t   variable_HP_smth2_Q15;
    float   prev_HB_gain;
    float   hp_mem[4];
    int          mode;
    int          prev_mode;
    int          prev_channels;
    int          prev_framesize;
    int          bandwidth;
    /* Bandwidth determined automatically from the rate (before any other adjustment) */
    int          auto_bandwidth;
    int          silk_bw_switch;
    /* Sampling rate (at the API level) */
    int          first;
    float* energy_masking;
    StereoWidthState width_mem;
    float   delay_buffer[MAX_ENCODER_BUFFER * 2];
    int          detected_bandwidth;
    int          nb_no_activity_ms_Q1;
    float   peak_signal_energy;
    int          nonfinal_frame; /* current frame is not the final in a packet */
    uint32_t  rangeFinal;
};

class AudioFeature {
public:
    virtual const wchar_t* Name() = 0;
    virtual bool IncludeInAllFeatures() { return true; }
    virtual bool Active() { return IsActive; }

    virtual void Init() {}

    // started might be implemented later
	virtual void OnVoice(float* frames, int fcnt, int channels, bool started = false) {}

	bool IsActive = false;
};