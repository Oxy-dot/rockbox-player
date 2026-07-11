# rockbox-player

Every messages gonna be encrypt by AES256-GCM
On start server, u need to create file on path <PATH> (for tests u can simply insert him on server launch)
Before

## Request Message Structure

[not secured]
4 bytes - size (max 5mb);

[secured]
3 bytes - player id;
3 bytes - current utc time with seconds;
2 bytes - unsigned int nonce;
1 byte - command;
N-bytes - command reserved bytes;
# rockbox-player

Every messages gonna be encrypt by AES256-GCM
On start server, u need to create file on path <PATH> (for tests u can simply insert him on server launch)

## Request Message Structure

[non encrypted]
3 bytes - size (max request size 5mb);
12 bytes - open nonce (ASE256 rule);

[encrypted]
3 bytes - player id;
3 bytes - current utc time with seconds;
2 bytes - unsigned int random nonce;
1 byte - command;
N-bytes - command reserved bytes;


## Response Message Structure

3 bytes - player id;
2 bytes - unsigned int nonce;
1 byte - command;
N-bytes - request reserved bytes;

## Commands
# rockbox-player

Every messages gonna be encrypt by AES256-GCM
On start server, u need to create file on path <PATH> (for tests u can simply insert him on server launch)

## Request Message Structure

[non encrypted]
3 bytes - size (max request size 5mb);
12 bytes - open nonce (ASE256 rule);

[encrypted]
3 bytes - player id;
3 bytes - current utc time with seconds;
2 bytes - unsigned int random nonce;
1 byte - command;
N-bytes - command reserved bytes;


## Response Message Structure

3 bytes - player id;
2 bytes - unsigned int nonce;
1 byte - command;
N-bytes - request reserved bytes;

## Commands

1. Pause

**Request**
Command = 0x01;
No command reserved bytes;
**Response**
1 byte - Result; 0 or 1

2. Next Track

**Request**
Command = 0x02;
No command reserved bytes;
** Response **
1 byte - Result; 0 or 1
1. Pause

**Request**
Command = 0x01;
No command reserved bytes;
**Response**
1 byte - Result; 0 or 1

2. Next Track

**Request**
Command = 0x02;
No command reserved bytes;
** Response **
1 byte - Result; 0 or 1

## Response Message Structure

3 bytes - player id;
2 bytes - unsigned int nonce;
1 byte - command;
N-bytes - request reserved bytes;

## Commands

1. Pause

** Request **
Command = 0x01;
No command reserved bytes;
** Response **
1 byte - Result; 0 or 1

2. Next Track

** Request **
Command = 0x0
