#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdint.h>


#define BUFFER_SIZE 8

typedef struct Ring_buffer
{
    uint8_t buffer[BUFFER_SIZE];
    uint8_t head;
    uint8_t tail;
    uint8_t count;

}RingBuffer;


void ringbuffer_init(RingBuffer *rb)
{
    //Initialize all the variables
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;

    //clear the buffer 
    memset(rb->buffer, 0, BUFFER_SIZE);
}


uint8_t ringbuf_count(RingBuffer *rb)
{
    //Returns Count value
    return rb->count;
}

uint8_t is_ringbuf_full(RingBuffer *rb)
{
    //Check whether buffer is full or not
    return (rb->count == BUFFER_SIZE);
}

uint8_t is_ringbuf_empty(RingBuffer *rb)
{
    //Check whether buffer is empty or not
    return (rb->count == 0);
}


int ringbuf_write(RingBuffer *rb, uint8_t data)
{
    //check whether buffer is full or not
    if(is_ringbuf_full(rb))
    {
        return -1;
    }
    
    //write the data into buffer at head position
    rb->buffer[rb->head] = data;

    //Move head to next position
    rb->head = (rb->head + 1) & (BUFFER_SIZE - 1);

    //Increment the count value
    rb->count++;

    return 0;
}

int ringbuf_read(RingBuffer *rb, uint8_t *data)
{
    //Check whether buffer is empty or not
    if(is_ringbuf_empty(rb))
    {
        return -1;
    }

    //Read the data from Tail position
    *data = rb->buffer[rb->tail];

    //Move tail to next position 
    rb->tail = (rb->tail + 1) & (BUFFER_SIZE - 1);

    //Decrement the count value
    rb->count--;

    return 0;

}


int main()
{
    RingBuffer rb;
    uint8_t value;

    ringbuffer_init(&rb);

    uint8_t data[] = {0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48};

    //Write data into the buffer
    for(uint8_t i = 0; i < BUFFER_SIZE; i++)
    {
        if(ringbuf_write(&rb, data[i]) == 0)
        {
            //Check if count is equal to BUFFER_SIZE
            if(ringbuf_count(&rb) == BUFFER_SIZE)
            {
                printf("[WRITE] 0x%02X -> OK (count=%u) FULL\n", 
                    (unsigned int)data[i], (unsigned int) ringbuf_count(&rb));
            }
            else
            {
                printf("[WRITE] 0x%02X -> OK (count=%u)\n", 
                    (unsigned int)data[i], (unsigned int) ringbuf_count(&rb));
            }
        }
    }


    //Try to write one extra byte
    if(is_ringbuf_full(&rb))
    {
        printf("[WRITE] 0x99 -> FAIL (buffer full)\n");
    }
    else
    {
        ringbuf_write(&rb, 0x99);
        printf("[WRITE] 0x99 -> OK (count=%u)\n", 
                 (unsigned int) ringbuf_count(&rb));
    }

    //Read 3 values from Buffer
    for(uint8_t i = 0; i < 3; i++)
    {
        //If buffer is not empty
        if(ringbuf_read(&rb, &value) == 0)
        {
            printf("[READ] -> 0x%02X (count=%u)\n", 
                (unsigned int)value, (unsigned int)ringbuf_count(&rb));
        }
        else
        {
            printf("[READ] -> FAIL (buffer empty)\n");
        }
    }

    //Write 3 values at empty space in buffer
    uint8_t new_data[] = {0x49, 0x4A, 0x4B};

    for(uint8_t i = 0; i < 3; i++)
    {
        if(ringbuf_write(&rb, new_data[i]) == 0)
        {
            printf("[WRITE] 0x%02X -> OK (count=%u)\n", 
                (unsigned int)new_data[i], (unsigned int)ringbuf_count(&rb));
        }
    }

    
    //Read all values from buffer
    for(uint8_t i = 0; i < BUFFER_SIZE; i++)
    {
        if(ringbuf_read(&rb, &value) == 0)
        {
            printf("[READ] -> 0x%02X (count=%u)\n",
                (unsigned int)value, (unsigned int)ringbuf_count(&rb));
        }
    }

    //check buffer is empty or not
    if(is_ringbuf_empty(&rb))
    {
        printf("[READ] (empty) -> FAIL (buffer empty)\n");
    }
    else
    {
        ringbuf_read(&rb, &value);
        printf("[READ] -> 0x%02X (count=%u)\n",
                (unsigned int)value, (unsigned int)ringbuf_count(&rb));
    }

    return 0;
}












