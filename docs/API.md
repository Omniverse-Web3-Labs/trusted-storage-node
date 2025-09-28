# API

RPC-style API over HTTP

Request type is **POST**

## **/v0/filestore/add**

used to store a file

**body:**

{

"cid": "<string>"

}

**cURL Example**

curl -H "Content-Type:application/json" -X POST --data "{\"cid\": \"QmdHUb7ttiCvFGqf8D3L5PH7iomPx86ZAarH8xKrjwgqZT\"}" http://127.0.0.1:7891/v0/filestore/add



## /v0/filestore/delete

used to delete a file

**body:**

{

"cid": "<string>"

}

**cURL Example**

curl -H "Content-Type:application/json" -X POST --data "{\"cid\": \"QmdHUb7ttiCvFGqf8D3L5PH7iomPx86ZAarH8xKrjwgqZT\"}" http://127.0.0.1:7891/v0/filestore/delete
