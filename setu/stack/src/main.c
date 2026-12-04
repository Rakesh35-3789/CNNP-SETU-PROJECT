#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

/* =========================================================================
 * SETU-STACK Checkpoint CP0: Flow-Controlled ByteStream + Capacity Engine
 * ========================================================================= */

typedef struct {
    uint8_t *buffer;
    size_t capacity;
    size_t head;
    size_t tail;
    size_t size;
    size_t total_written;
    size_t total_read;
    bool input_ended;
} ByteStream;

ByteStream *bytestream_create(size_t capacity) {
    ByteStream *bs = (ByteStream *)malloc(sizeof(ByteStream));
    if (!bs) return NULL;
    bs->buffer = (uint8_t *)malloc(capacity);
    if (!bs->buffer) {
        free(bs);
        return NULL;
    }
    bs->capacity = capacity;
    bs->head = 0;
    bs->tail = 0;
    bs->size = 0;
    bs->total_written = 0;
    bs->total_read = 0;
    bs->input_ended = false;
    return bs;
}

size_t bytestream_remaining_capacity(const ByteStream *bs) {
    return bs->capacity - bs->size;
}

size_t bytestream_write(ByteStream *bs, const uint8_t *data, size_t len) {
    if (bs->input_ended || len == 0) return 0;
    size_t avail = bytestream_remaining_capacity(bs);
    size_t to_write = (len < avail) ? len : avail;
    for (size_t i = 0; i < to_write; i++) {
        bs->buffer[bs->tail] = data[i];
        bs->tail = (bs->tail + 1) % bs->capacity;
    }
    bs->size += to_write;
    bs->total_written += to_write;
    return to_write;
}

size_t bytestream_read(ByteStream *bs, uint8_t *out, size_t len) {
    size_t to_read = (len < bs->size) ? len : bs->size;
    for (size_t i = 0; i < to_read; i++) {
        out[i] = bs->buffer[bs->head];
        bs->head = (bs->head + 1) % bs->capacity;
    }
    bs->size -= to_read;
    bs->total_read += to_read;
    return to_read;
}

void bytestream_end_input(ByteStream *bs) {
    bs->input_ended = true;
}

bool bytestream_eof(const ByteStream *bs) {
    return bs->input_ended && (bs->size == 0);
}

void bytestream_destroy(ByteStream *bs) {
    if (!bs) return;
    free(bs->buffer);
    free(bs);
}

/* =========================================================================
 * Core Mathematical Engine: Nyquist, Shannon, Overhead, BDP & Mathis
 * ========================================================================= */

double calc_nyquist_bps(double bandwidth_hz, int levels) {
    if (bandwidth_hz <= 0.0 || levels < 2) return 0.0;
    return 2.0 * bandwidth_hz * log2((double)levels);
}

double calc_shannon_bps(double bandwidth_hz, double snr_db) {
    if (bandwidth_hz <= 0.0) return 0.0;
    double snr_linear = pow(10.0, snr_db / 10.0);
    return bandwidth_hz * log2(1.0 + snr_linear);
}

double calc_effective_goodput_bps(double raw_bps, size_t mtu, size_t l2_l7_overhead) {
    if (mtu <= l2_l7_overhead) return 0.0;
    double efficiency = (double)(mtu - l2_l7_overhead) / (double)mtu;
    return raw_bps * efficiency;
}

double calc_bdp_bytes(double bandwidth_bps, double rtt_sec) {
    return (bandwidth_bps * rtt_sec) / 8.0;
}

double calc_mathis_tcp_bps(size_t mss_bytes, double rtt_sec, double loss_prob) {
    if (rtt_sec <= 0.0 || loss_prob <= 0.0) return 0.0;
    double bw_bytes_per_sec = (double)mss_bytes / (rtt_sec * sqrt(loss_prob));
    return bw_bytes_per_sec * 8.0;
}

int main(void) {
    printf("==================================================================\n");
    printf("  SETU Project - Shannon Capacity & Nyquist Rate Calculator (CP0)\n");
    printf("==================================================================\n\n");

    double bw_hz = 20e6;       /* 20 MHz channel */
    int levels = 16;           /* 16-QAM / 16 discrete levels */
    double snr_db = 25.0;      /* 25 dB SNR */
    size_t mtu = 1500;
    size_t overhead = 14 + 20 + 20 + 29; /* Eth (14) + IPv4 (20) + TCP (20) + TLS (29) */
    double rtt_sec = 0.012;    /* 12 ms RTT */
    double loss_p = 0.001;     /* 0.1% packet loss */

    double nyquist = calc_nyquist_bps(bw_hz, levels);
    double shannon = calc_shannon_bps(bw_hz, snr_db);
    double goodput = calc_effective_goodput_bps(shannon, mtu, overhead);
    double bdp = calc_bdp_bytes(shannon, rtt_sec);
    double mathis = calc_mathis_tcp_bps(mtu - 40, rtt_sec, loss_p);

    printf("[1] Channel Parameters : B = %.2f MHz | Levels (L) = %d | SNR = %.1f dB\n",
           bw_hz / 1e6, levels, snr_db);
    printf("[2] Nyquist Bit Rate   : %.2f Mbps\n", nyquist / 1e6);
    printf("[3] Shannon Capacity   : %.2f Mbps\n", shannon / 1e6);
    printf("[4] L2-L7 Goodput Bound: %.2f Mbps (MTU=%zu B, Overhead=%zu B)\n",
           goodput / 1e6, mtu, overhead);
    printf("[5] Bandwidth-Delay    : %.2f KB (at RTT = %.1f ms)\n",
           bdp / 1024.0, rtt_sec * 1000.0);
    printf("[6] Mathis TCP Bound   : %.2f Mbps (at loss p = %.3f)\n\n",
           mathis / 1e6, loss_p);

    /* CP0 ByteStream Flow-Control Verification */
    printf("--- Verifying CP0 Flow-Controlled ByteStream (Capacity = 16 B) ---\n");
    ByteStream *bs = bytestream_create(16);
    const char *msg = "SETU-CP0-STREAM-TEST-PAYLOAD";
    size_t msg_len = strlen(msg);

    size_t w1 = bytestream_write(bs, (const uint8_t *)msg, msg_len);
    printf("Attempted write of %zu bytes -> Accepted %zu bytes (buffer full)\n", msg_len, w1);

    uint8_t out[64] = {0};
    size_t r1 = bytestream_read(bs, out, 10);
    printf("Read %zu bytes: '%.*s' | Remaining capacity now: %zu bytes\n",
           r1, (int)r1, out, bytestream_remaining_capacity(bs));

    size_t w2 = bytestream_write(bs, (const uint8_t *)(msg + w1), msg_len - w1);
    bytestream_end_input(bs);
    size_t r2 = bytestream_read(bs, out + r1, msg_len - r1);
    printf("Drained remaining %zu bytes -> Reconstructed: '%s' | EOF=%s\n",
           r2, out, bytestream_eof(bs) ? "true" : "false");

    bytestream_destroy(bs);
    return 0;
}
