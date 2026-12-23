#pragma once
#ifndef DB_MARKETPRICE_H
#define DB_MARKETPRICE_H

enum { NUM_MARKET_ITEMS = 10, NUM_MARKET_CHAPTERS = 58 };

// Column of /boot/market_price.csv, sizeof 0xE8. Constructor 0x802178C4. The name is descriptive.
struct MarketPrice {
    MarketPrice() {
        for (int i = 0; i < NUM_MARKET_CHAPTERS; i++) {
            mRates[i] = 100.0f;
        }
    }

    float mRates[NUM_MARKET_CHAPTERS];  // +0x00, one per line of the file
};

extern "C" {
void fn_80217778();                          // reads /boot/market_price.csv
int fn_802179B4();                           // number of columns
float fn_802179BC(int column, int line);     // 1.0 if there is none
}

#endif  // DB_MARKETPRICE_H
