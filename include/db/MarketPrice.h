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

void LoadMarketPrice();                      // 0x80217778, name descriptive: reads /boot/market_price.csv
int GetMarketItemNum();                      // 0x802179B4, name descriptive: number of columns
float GetMarketRate(int column, int line);   // 0x802179BC, name descriptive: 1.0 if there is none

#endif  // DB_MARKETPRICE_H
