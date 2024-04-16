#include "BloomFilter.h"

int BloomFilter::computeHash(int key, int i) {
  if (i == HASH_1)
    return key % MAX_NUM_ENTRIES;
  else
    return (3 + (5 * key)) % MAX_NUM_ENTRIES;
}

bool BloomFilter::getElement(int i) {
  int byteIndex = (i / 8);
  int bitOffset = (i % 8);
  return (bitVector[byteIndex] >> bitOffset) & 1;
}

void BloomFilter::setElement(int i) {
  int byteIndex = (i / 8);
  int bitOffset = (i % 8);
  uint32_t mask = 1 << bitOffset;
  bitVector[byteIndex] = bitVector[byteIndex] | mask;
}

void BloomFilter::load(string tableName) {
  string fileName = "./" + tableName + "/bloomfilter.bin";
  ifstream is("ciphertext", ios::in);
  this->bitVector = vector<uint8_t>(istream_iterator<long long int>(is),
                                    istream_iterator<long long int>());
}

BloomFilter::BloomFilter(string tableName) { load(tableName); }

void BloomFilter::add(int key) {
  int k1 = this->computeHash(key, HASH_1);
  int k2 = this->computeHash(key, HASH_2);
  this->setElement(k1);
  this->setElement(k2);
}

bool BloomFilter::contains(int key) {
  int k1 = this->computeHash(key, HASH_1);
  int k2 = this->computeHash(key, HASH_2);
  return (this->getElement(k1) || this->getElement(k2));
}

void BloomFilter::dump(string tableName) {
  string fileName = "./" + tableName + "/bloomfilter.bin";
  ofstream os(fileName, ios::out);
  copy(begin(this->bitVector), end(this->bitVector),
       ostream_iterator<uint8_t>(os));
}
