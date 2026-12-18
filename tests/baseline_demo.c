/* Test-only prior active callback from this repo main; not firmware. */
static void baseline_timer(lv_timer_t * t) {
    (void)t;
#if GAUGE_DEMO_MODE
    // Slow display-only demo; starts with the supplied 195 / 58 / 172 values.
    float phase = (float)((esp_timer_get_time() / 1000) % 30000) / 30000.0f;
    float wave = sinf(phase * 6.28318530718f);
    ui_info1_set_values(195.0f + 10.0f * wave,
                        58.0f + 8.0f * wave,
                       172.0f + 12.0f * wave);
#else
    // Transmission temperature needs its verified CAN source; never substitute
    // engine oil temperature or a demo value for unavailable transmission data.
    ui_info1_set_values(g_gauge_data.water_temp_f,
                       g_gauge_data.oil_pressure_psi, NAN);
#endif
}
