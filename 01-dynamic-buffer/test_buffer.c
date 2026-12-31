#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "buffer_prac_gpt1.h"

//Table driven testing has not been implemented!
//TODO:
//     - TABLE DRIVEN TESTING
//     - FINISH CASES FOR INVALID INPUT

static void test_init(void) {
  //Arrange
  Buffer buf;

  //Act
  buffer_init(&buf);

  //Assert
  assert(buf.items == NULL);
  assert(buf.capacity == 0);
  assert(buf.count == 0);

  //Cleanup
  buffer_free(&buf);
}

static void test_first_append(void) {
  //Arrange
  const unsigned char alphabet_array [3] = { 'A', 'B', 'C'};
  Buffer buf = {0};

  //Act
  buffer_init(&buf);
  Status status1 = buffer_append(&buf, alphabet_array, sizeof(alphabet_array));
  int check = memcmp(alphabet_array, buf.items, 3);
  //Assert
  assert(status1 == PASS);
  assert(buf.items != NULL);
  assert(buf.capacity == 16);
  assert(buf.count == 3);
  assert(check == 0);

  //Cleanup
  buffer_free(&buf);

  //Arrange
  const unsigned char number_array [8] = { '1', '5', '3', '9',
					   'Z', '"', 'c', 'i'};
  //Act
  buffer_init(&buf);
  Status status2 = buffer_append(&buf, number_array, sizeof(number_array));
  int comparison = memcmp(number_array, buf.items, 8);
  
  //Assert
  assert(status2 == PASS);
  assert(buf.items != NULL);
  assert(buf.capacity == 16);
  assert(buf.count == 8);
  assert(comparison == 0);

  //Cleanup
  buffer_free(&buf);
}

static void test_multiple_append(void) {

  //Arrange
  Buffer buf = {0};
  const unsigned char ABC[3] = {'A', 'B', 'C'};
  const unsigned char DE[2] = {'D', 'E'};
  const unsigned char ABCDE[5] = { 'A', 'B', 'C', 'D', 'E' };

  //Act
  buffer_init(&buf);
  Status status_letters_1 = buffer_append(&buf, ABC, sizeof(ABC));
  Status status_letters_2 = buffer_append(&buf, DE, sizeof(DE));
  int comparison1 = memcmp(ABCDE, buf.items, sizeof(ABCDE));
  
  //Assert
  assert(status_letters_1 == PASS);
  assert(status_letters_2 == PASS);
  assert(buf.count == (sizeof(ABC) + sizeof(DE)));
  assert(buf.capacity == 16);
  assert(buf.items != NULL);
  assert(comparison1 == 0);

  //Cleanup
  buffer_free(&buf);

  //Arrange
  const unsigned char binary_data[6] = { 0xFF, 0xBD, 0x06,
				         0x46, 0xA3, 0xFF };
  unsigned int integer_data[100] = {0};
  for(unsigned int i = 0; i < 100; ++i) {
    integer_data[i] = i;
  }
  
  //Act
  buffer_init(&buf);
  Status status_binary_append = buffer_append(&buf, binary_data, sizeof(binary_data));
  Status status_letter_append = buffer_append(&buf, ABC, sizeof(ABC));
  Status status_integer_append = buffer_append(&buf, integer_data, sizeof(integer_data));
  int check_binary_append = memcmp(buf.items, binary_data, sizeof(binary_data));
  int check_letter_append = memcmp(buf.items + sizeof(binary_data), ABC, sizeof(ABC));
  int check_integer_append = memcmp((buf.items + sizeof(binary_data) + sizeof(ABC)), integer_data, sizeof(integer_data));
    
  //Assert
  assert(status_binary_append == PASS);
  assert(status_letter_append == PASS);
  assert(status_integer_append == PASS);
  assert(buf.count == (sizeof(binary_data) + sizeof(ABC) + sizeof(integer_data)));
  assert(buf.capacity == 512);
  assert(check_binary_append == 0);
  assert(check_letter_append == 0);
  assert(check_integer_append == 0);
  
  //Cleanup
  buffer_free(&buf);
}

static void test_growth(void) {
  //Arrange
  Buffer buf = {0};
  
  //Act
  buffer_init(&buf);
  Status status_grow_0 = buffer_grow(&buf, 0);
 
  //Assert
  assert(status_grow_0 == PASS);
  assert(buf.count == 0);
  assert(buf.items == NULL);
  assert(buf.capacity == 0);

  //Cleanup
  buffer_free(&buf);

  //Arrange

  //Act
  buffer_init(&buf);
  Status status_grow_16 = buffer_grow(&buf, 16);

  //Assert
  assert(status_grow_16 == PASS);
  assert(buf.count == 0);
  assert(buf.items != NULL);
  assert(buf.capacity == 16);

  //Cleanup
  buffer_free(&buf);
  
  //Arrange

  //Act
  buffer_init(&buf);
  Status status_grow_10 = buffer_grow(&buf, (16 << 10));

  //Assert
  assert(status_grow_10 == PASS);
  assert(buf.count == 0);
  assert(buf.items != NULL);
  assert(buf.capacity == (16 << 10));

  //Cleanup
  buffer_free(&buf);
}

static void test_invalid_input(void) { //TODO: not completed | most cases unaccounted for
  //Arrange
  Buffer buf = {0};
  const unsigned char binary_data[6] = { 0xFF, 0xBD, 0x06,
				         0x46, 0xA3, 0xFF };
  
  //Act
  buffer_init(&buf);
  Status status_first = buffer_append(&buf, binary_data, sizeof(binary_data));
  assert(status_first == PASS);

  unsigned char *old_items = buf.items;
  size_t old_count = buf.count;
  size_t old_capacity = buf.capacity;

  Status status_second = buffer_append(&buf, NULL, 10);

  //Assert
  
  assert(status_second == ERR_BUFFER_INVALID);
  assert(old_items == buf.items);
  assert(old_count == buf.count);
  assert(old_capacity == buf.capacity);

  //Cleanup
  buffer_free(&buf);
}

  /***
      Not necessary to accomadate > (SIZE_MAX/2) because
      no practical machine can perform malloc(SIZE_MAX/2);

  ***/

static void test_overflow(void) {
  //Arrange
  Buffer buf1 = {0};
  Buffer buf2 = {0};
  Buffer buf3 = {0};
  size_t overflow_full = SIZE_MAX;
  //Act

  buffer_init(&buf1);
  buffer_init(&buf2);
  Status status_1_normal_by_1    = buffer_grow(&buf1, 1);
  Status status_1_overflow       = buffer_grow(&buf1, overflow_full);
  Status status_2_normal_by_1    = buffer_grow(&buf2, 1);
  Status status_2_normal         = buffer_grow(&buf2, overflow_full - 1);
  Status status_2_overflow       = buffer_grow(&buf2, overflow_full);
  
  //Assert
  
  assert(status_1_normal_by_1 == PASS);
  assert(status_1_overflow == ERR_OVERFLOW_BUFFERSIZE);
  assert(status_2_normal_by_1 == PASS);
  assert(status_2_normal == ERR_OVERFLOW_BUFFERSIZE);
  assert(status_2_overflow == ERR_OVERFLOW_BUFFERSIZE);
  
  //Cleanup
  buffer_free(&buf1);
  buffer_free(&buf2);
  buffer_free(&buf3);
}

static void test_clear(void) {
  //Arrange
  Buffer buf = {0};
  const unsigned char binary_data[6] = { 0xFF, 0xBD, 0x06,
				         0x46, 0xA3, 0xFF };
  unsigned int integer_data[100] = {0};
  for(unsigned int i = 0; i < 100; ++i) {
    integer_data[i] = i;
  }
  
  //Act
  buffer_init(&buf);
  Status status1 = buffer_append(&buf, binary_data, sizeof(binary_data));
  buffer_clear(&buf);
  unsigned char *temp  = buf.items;
  size_t temp_count    = buf.count;
  size_t temp_capacity = buf.capacity;
  Status status2 = buffer_append(&buf, integer_data, sizeof(integer_data));
  int check = memcmp(buf.items, integer_data, sizeof(integer_data));

  //Assert
  assert(status1 == PASS);
  assert(temp != NULL);
  assert(temp_count == 0);
  assert(temp_capacity == 16);
  assert(status2 == PASS);
  assert(check == 0);
  assert(buf.items != NULL);
  assert(buf.count == 400);
  assert(buf.capacity == 512);
  
  //Cleanup
  buffer_free(&buf);
}

static void test_free(void) {
  Buffer buf = {0};
  buffer_free(&buf);
  buffer_free(&buf);
}

int main () {

  test_init();
  test_first_append();
  test_multiple_append();
  test_growth();
  test_invalid_input();
  test_overflow();
  test_clear();
  test_free();

  puts("All tests passed!");
  
  
  return 0;
}
